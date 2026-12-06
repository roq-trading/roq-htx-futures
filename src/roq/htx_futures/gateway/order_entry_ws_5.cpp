/* Copyright (c) 2017-2026, Hans Erik Thrane */

#include "roq/htx_futures/gateway/order_entry_ws_5.hpp"

#include "roq/mask.hpp"

#include "roq/utils/safe_cast.hpp"

#include "roq/utils/exceptions/unhandled.hpp"

#include "roq/utils/metrics/factory.hpp"

#include "roq/server/oms/exceptions.hpp"

#include "roq/htx_futures/protocol/json/encoder.hpp"
#include "roq/htx_futures/protocol/json/map.hpp"
#include "roq/htx_futures/protocol/json/utils.hpp"

#include "roq/htx_futures/protocol/json/response5_multiple.hpp"
#include "roq/htx_futures/protocol/json/response5_single.hpp"

using namespace std::literals;

namespace roq {
namespace htx_futures {
namespace gateway {

// === CONSTANTS ===

namespace {
auto const NAME = "om"sv;

auto const SUPPORTS = Mask<SupportType>{};

auto const SUPPORTS_WSAPI = Mask{
    SupportType::ORDER_ACK,
    SupportType::BATCH_ORDER,
    SupportType::CREATE_ORDER,
    SupportType::CANCEL_ORDER,
};

size_t const MAX_DECODE_BUFFER_DEPTH = 1;
}  // namespace

// === HELPERS ===

namespace {
auto create_name(auto stream_id) {
  return fmt::format("{}:{}"sv, stream_id, NAME);
}

auto create_connection(auto &handler, auto &settings, auto &context, auto &shared) {
  auto uri = settings.ws.order2_uri;
  auto config = web::socket::Client::Config{
      // connection
      .interface = {},
      .uris = {&uri, 1},
      .host = {},
      .validate_certificate = settings.net.tls_validate_certificate,
      // connection manager
      .connection_timeout = settings.net.connection_timeout,
      .disconnect_on_idle_timeout = {},
      .always_reconnect = true,
      // proxy
      .proxy = {},
      // http
      .user_agent = ROQ_PACKAGE_NAME,
      .request_timeout = {},
      .ping_frequency = settings.ws.ping_freq,
      // implementation
      .decode_buffer_size = settings.misc.decode_buffer_size,
      .encode_buffer_size = settings.misc.encode_buffer_size,
  };
  return web::socket::Client::create(handler, context, config, shared.throttle, []() { return std::string(); });
}

auto create_auth_path(auto &settings) {
  return settings.ws.order2_uri.get_path();
}

struct create_metrics final : public utils::metrics::Factory {
  create_metrics(auto &settings, auto &group, auto const &function) : utils::metrics::Factory{settings.app.name, group, function} {}
};
}  // namespace

// === IMPLEMENTATION ===

OrderEntryWS5::OrderEntryWS5(Handler &handler, io::Context &context, uint16_t stream_id, Account &account, Shared &shared, Request &request)
    : server::OrderActionStream{stream_id, account.name, shared.settings.misc.disable_ws_api ? SUPPORTS : SUPPORTS_WSAPI}, handler_{handler},
      name_{create_name(stream_id)}, connection_{create_connection(*this, shared.settings, context, shared)}, auth_path_{create_auth_path(shared.settings)},
      decode_buffer_{shared.settings.misc.decode_buffer_size, MAX_DECODE_BUFFER_DEPTH},
      counter_{
          .disconnect = create_metrics(shared.settings, name_, "disconnect"sv),
      },
      profile_{
          .parse = create_metrics(shared.settings, name_, "parse"sv),
          .close = create_metrics(shared.settings, name_, "close"sv),
          .error = create_metrics(shared.settings, name_, "error"sv),
          .ping = create_metrics(shared.settings, name_, "ping"sv),
          .auth = create_metrics(shared.settings, name_, "auth"sv),
          .create_order = create_metrics(shared.settings, name_, "create_order"sv),
          .cancel_order = create_metrics(shared.settings, name_, "cancel_order"sv),
          .cancel_all_orders = create_metrics(shared.settings, name_, "cancel_all_orders"sv),
      },
      latency_{
          .ping = create_metrics(shared.settings, name_, "ping"sv),
      },
      account_{account}, shared_{shared}, request_{request}, inflate_{core::zlib::Inflate::GZIP_NO_HEADER} {
}

// server::Stream

void OrderEntryWS5::operator()(Trace<Start> const &event) {
  (*connection_)(event);
}

void OrderEntryWS5::operator()(Trace<Stop> const &event) {
  (*connection_)(event);
}

void OrderEntryWS5::operator()(Trace<Timer> const &event) {
  if ((*connection_)(event)) {
    if (ready()) {
    }
  }
}

void OrderEntryWS5::operator()(metrics::Writer &writer) const {
  writer
      // counter
      .write(counter_.disconnect, metrics::Type::COUNTER)
      // profile
      .write(profile_.parse, metrics::Type::PROFILE)
      .write(profile_.close, metrics::Type::PROFILE)
      .write(profile_.error, metrics::Type::PROFILE)
      .write(profile_.ping, metrics::Type::PROFILE)
      .write(profile_.auth, metrics::Type::PROFILE)
      .write(profile_.create_order, metrics::Type::PROFILE)
      .write(profile_.cancel_order, metrics::Type::PROFILE)
      .write(profile_.cancel_all_orders, metrics::Type::PROFILE)
      // latency
      .write(latency_.ping, metrics::Type::LATENCY);
}

void OrderEntryWS5::operator()(Trace<ConnectionStatus> const &event, std::string_view const &reason) {
  auto &[trace_info, connection_status] = event;
  if (update(connection_status, reason)) {
    auto stream_status = StreamStatus{
        .stream_id = stream_id,
        .account = account,
        .supports = supports,
        .transport = Transport::TCP,
        .protocol = Protocol::WS,
        .encoding = {Encoding::JSON},
        .priority = Priority::PRIMARY,
        .connection_status = connection_status,
        .reason = reason,
        .interface = (*connection_).get_interface(),
        .proxy = (*connection_).get_proxy(),
        .peer = (*connection_).get_current_peer(),
        .authority = (*connection_).get_current_authority(),
        .path = (*connection_).get_current_path(),
    };
    log::info("stream_status={}"sv, stream_status);
    create_trace_and_dispatch(shared_.dispatcher, trace_info, stream_status);
  }
}

// server::OrderActionStream

void OrderEntryWS5::operator()(Trace<server::oms::Batch> const &event) {
  profile_.create_order([&]() {
    auto &[trace_info, batch] = event;
    auto message = protocol::json::Encoder::batch_order_ws_v5(encode_buffer_, batch, account_.margin_mode);
    log::debug_info<2>(R"(message="{}")"sv, message);
    (*connection_).send_text(message);
  });
}

void OrderEntryWS5::operator()(
    Trace<CreateOrder> const &event, server::oms::Order const &order, server::oms::RefData const &ref_data, std::string_view const &request_id) {
  profile_.create_order([&]() {
    auto &[trace_info, create_order] = event;
    auto message = protocol::json::Encoder::create_order_ws_v5(encode_buffer_, create_order, order, ref_data, request_id, account_.margin_mode);
    log::debug_info<2>(R"(message="{}")"sv, message);
    (*connection_).send_text(message);
  });
}

void OrderEntryWS5::operator()(
    Trace<ModifyOrder> const &,
    server::oms::Order const &,
    server::oms::RefData const &,
    [[maybe_unused]] std::string_view const &request_id,
    [[maybe_unused]] std::string_view const &previous_request_id) {
  throw server::oms::NotSupported{"not supported"sv};
}

void OrderEntryWS5::operator()(
    Trace<CancelOrder> const &event,
    server::oms::Order const &order,
    server::oms::RefData const &ref_data,
    std::string_view const &request_id,
    std::string_view const &previous_request_id) {
  profile_.cancel_order([&]() {
    auto &[trace_info, cancel_order] = event;
    auto message = protocol::json::Encoder::cancel_order_ws_v5(encode_buffer_, cancel_order, order, ref_data, request_id, previous_request_id);
    log::debug_info<2>(R"(message="{}")"sv, message);
    (*connection_).send_text(message);
  });
}

void OrderEntryWS5::operator()(Trace<CancelAllOrders> const &event, std::string_view const &request_id) {
  profile_.cancel_all_orders([&]() {
    auto &[trace_info, cancel_all_orders] = event;
    auto helper = [&](auto &symbol) {
      auto message = protocol::json::Encoder::cancel_all_orders_ws_v5(encode_buffer_, cancel_all_orders, request_id, symbol);
      log::debug_info<2>(R"(message="{}")"sv, message);
      (*connection_).send_text(message);
    };
    if (shared_.dispatcher.get_all_order_symbols(helper, account_.name)) {
    } else {
      log::warn("*** NOT POSSIBLE TO CANCEL ALL OPEN ORDERS (NO SYMBOLS) ***"sv);
    }
  });
}

// web::socket::Client::Handler

void OrderEntryWS5::operator()(Trace<web::socket::Connected> const &) {
}

void OrderEntryWS5::operator()(Trace<web::socket::Disconnected> const &event) {
  auto &[trace_info, disconnected] = event;
  ++counter_.disconnect;
  publish(trace_info, ConnectionStatus::DISCONNECTED);
}

void OrderEntryWS5::operator()(Trace<web::socket::Latency> const &event) {
  auto &[trace_info, latency] = event;
  auto external_latency = ExternalLatency{
      .stream_id = stream_id,
      .account = account,
      .latency = latency.sample,
  };
  create_trace_and_dispatch(shared_.dispatcher, trace_info, external_latency);
  latency_.ping.update(latency.sample);
}

void OrderEntryWS5::operator()(Trace<web::socket::Ready> const &event) {
  auto &[trace_info, ready] = event;
  send_login(trace_info);
  publish(trace_info, ConnectionStatus::AUTHENTICATING);
}

void OrderEntryWS5::operator()(Trace<web::socket::Close> const &event) {
  auto &[trace_info, close] = event;
  log::warn("close={}"sv, close);
}

void OrderEntryWS5::operator()(Trace<web::socket::Text> const &) {
  log::fatal("Unexpected"sv);
}

void OrderEntryWS5::operator()(Trace<web::socket::Binary> const &event) {
  auto &[trace_info, binary] = event;
  if (inflate_.decode(binary.payload, inflate_buffer_, [&](auto &payload) {
        std::string_view message{reinterpret_cast<char const *>(std::data(payload)), std::size(payload)};
        parse(trace_info, message);
      })) {
  } else {
    log::fatal("Failed to decode message"sv);
  }
}

// protocol::json::Parser5::Handler

void OrderEntryWS5::operator()(Trace<protocol::json::Close2> const &) {
  profile_.close([&]() {
    log::warn("Exchange requested connection closed"sv);
    (*connection_).close();
  });
}

void OrderEntryWS5::operator()(Trace<protocol::json::Error2> const &event) {
  profile_.error([&]() {
    auto &[trace_info, error] = event;
    log::error("error={}"sv, error);
  });
}

void OrderEntryWS5::operator()(Trace<protocol::json::Ping> const &event) {
  profile_.ping([&]() {
    auto &[trace_info, ping] = event;
    send_pong(ping.timestamp);
  });
}

void OrderEntryWS5::operator()(Trace<protocol::json::Auth> const &event) {
  profile_.auth([&]() {
    auto &[trace_info, auth] = event;
    if (auth.err_code == 0) {
      publish(trace_info, ConnectionStatus::READY);
    } else {
      if (shared_.settings.app.disable_strict_logon) {
        log::error("auth={}"sv, auth);
        log::warn("Disconneting..."sv);
        (*connection_).close();
      } else {
        log::fatal("auth={}"sv, auth);
      }
    }
  });
}

void OrderEntryWS5::operator()(Trace<protocol::json::Sub> const &) {
  log::fatal("Unexpected"sv);
}

// note!
//   we drop any response with success because there's virtually no information, instead we wait for the streaming update
//   we process any response with failure because we get the error code/message
void OrderEntryWS5::operator()(Trace<protocol::json::Response5> const &event) {
  auto &[trace_info, response] = event;
  log::info<2>("response={}"sv, response);
  auto [request_type, request_id, version, multiple] = protocol::json::Encoder::split_cid(response.cid);
  log::info<4>(R"(request_type={}, request_id="{}", version={})"sv, request_type, request_id, version);
  auto request_status = response.code == 200 ? RequestStatus::ACCEPTED : RequestStatus::REJECTED;
  auto helper = [&](Error error, std::string_view const &text, std::string_view const &external_order_id, std::string_view const &client_order_id) {
    auto response_2 = server::oms::Response{
        .request_type = request_type,
        .origin = Origin::EXCHANGE,
        .request_status = request_status,
        .error = error,
        .text = text,
        .version = version,
        .request_id = request_id,
        .external_trace_id = {},
        .external_order_id = external_order_id,
        .client_order_id = client_order_id,
        .quantity = NaN,
        .price = NaN,
    };
    create_trace_and_dispatch(shared_.dispatcher, trace_info, response_2, stream_id);
  };
  switch (request_type) {
    using enum RequestType;
    case UNDEFINED: {
      protocol::json::Response5Multiple data{response.data, decode_buffer_};
      auto cancel_all_orders_ack = CancelAllOrdersAck{
          .stream_id = stream_id,
          .account = account_.name,
          .order_id = {},
          .exchange = shared_.settings.exchange,
          .symbol = {},
          .side = {},
          .origin = Origin::EXCHANGE,
          .request_status = request_status,
          .error = map(response.code),
          .text = response.message,
          .request_id = request_id,
          .external_account = {},
          .number_of_affected_orders = roq::utils::safe_cast(std::size(data.data)),
          .round_trip_latency = {},
          .user = {},
          .strategy_id = {},
      };
      create_trace_and_dispatch(shared_.dispatcher, trace_info, cancel_all_orders_ack);
      for (auto &item : data.data) {
        if (item.code != 200) {
          log::warn("Failed to cancel: {}"sv, item);
        }
      }
      break;
    }
    case CREATE_ORDER:
    case MODIFY_ORDER:
    case CANCEL_ORDER:
      if (multiple) {
        protocol::json::Response5Multiple data{response.data, decode_buffer_};
        for (auto &item : data.data) {
          if (item.code != 200) {
            auto error = map(item.code).template get<Error>();
            helper(error, item.message, {}, item.client_order_id);
          }
        }
      } else {
        if (response.code != 200) {
          auto error = map(response.code).template get<Error>();
          if (std::empty(response.data)) {
            helper(error, response.message, {}, {});
          } else if (shared_.settings.app.disable_strict_order_ack) {
            protocol::json::Response5Single data{response.data};
            helper(error, response.message, data.order_id, data.client_order_id);
          }
        }
      }
      break;
  }
}

void OrderEntryWS5::operator()(Trace<protocol::json::Account5> const &) {
  log::fatal("Unexpected"sv);
}

void OrderEntryWS5::operator()(Trace<protocol::json::Positions5> const &) {
  log::fatal("Unexpected"sv);
}

void OrderEntryWS5::operator()(Trace<protocol::json::MatchOrders5> const &) {
  log::fatal("Unexpected"sv);
}

void OrderEntryWS5::operator()(Trace<protocol::json::Orders5> const &) {
  log::fatal("Unexpected"sv);
}

// helpers

void OrderEntryWS5::send_pong(std::chrono::milliseconds timestamp) {
  auto message = fmt::format(
      R"({{)"
      R"("op":"pong",)"
      R"("ts":{})"
      R"(}})"sv,
      timestamp.count());
  log::debug(R"(message="{}")"sv, message);
  (*connection_).send_text(message);
}

void OrderEntryWS5::send_login(TraceInfo const &trace_info) {
  auto message = account_.create_ws_auth(trace_info, auth_path_);
  log::debug(R"(message="{}")"sv, message);
  (*connection_).send_text(message);
}

void OrderEntryWS5::parse(TraceInfo const &trace_info, std::string_view const &message) {
  log::info<5>(R"(message="{}")"sv, message);
  profile_.parse([&]() {
    auto log_message = [&]() { log::warn(R"(*** PLEASE REPORT *** message="{}")"sv, message); };
    try {
      if (!protocol::json::Parser5::dispatch(*this, message, decode_buffer_, trace_info, shared_.settings.app.disable_strict_parsing)) {
        log_message();
      }
    } catch (...) {
      log_message();
      utils::exceptions::Unhandled::terminate();
    }
  });
}

}  // namespace gateway
}  // namespace htx_futures
}  // namespace roq
