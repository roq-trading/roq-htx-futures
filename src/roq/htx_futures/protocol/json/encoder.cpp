/* Copyright (c) 2017-2026, Hans Erik Thrane */

#include "roq/htx_futures/protocol/json/encoder.hpp"

#include "roq/logging.hpp"

#include "roq/decimal.hpp"

#include "roq/utils/charconv/from_chars.hpp"

#include "roq/utils/hash/fnv.hpp"

#include "roq/htx_futures/protocol/json/map.hpp"
#include "roq/htx_futures/protocol/json/utils.hpp"

using namespace std::literals;

namespace roq {
namespace htx_futures {
namespace protocol {
namespace json {

// === CONSTANTS ===

namespace {
constexpr auto const OP_CREATE_ORDER = "P"sv;
constexpr auto const OP_CANCEL_ORDER = "C"sv;
constexpr auto const OP_CANCEL_ALL_ORDERS = "X"sv;
}  // namespace

// === IMPLEMENTATION ===

// --- v1 ---

// REST

std::string_view Encoder::create_order_info_query(
    std::string &buffer,
    std::string_view const &client_order_id,
    std::string_view const &external_order_id,
    std::string_view const &symbol,
    roq::MarginMode margin_mode) {
  buffer.clear();
  if (std::empty(external_order_id)) {
    fmt::format_to(std::back_inserter(buffer), "&client_order_id={}"sv, client_order_id);
  }
  auto margin_mode_2 = map(margin_mode).template get<json::MarginMode>().as_raw_text();
  fmt::format_to(
      std::back_inserter(buffer),
      "&contract_code={}"
      "&margin_mode={}"sv,
      symbol,
      margin_mode_2);
  if (!std::empty(external_order_id)) {
    fmt::format_to(std::back_inserter(buffer), "&order_id={}"sv, external_order_id);
  }
  return buffer;
}

// lever_rate
// self_match_prevent
// stop-loss ??? => sl_
std::string_view Encoder::create_order(
    std::string &buffer,
    CreateOrder const &create_order,
    server::oms::Order const &,
    server::oms::RefData const &ref_data,
    std::string_view const &request_id) {
  buffer.clear();
  auto direction = map(create_order.side).template get<protocol::json::Direction>();
  auto order_price_type =
      map(create_order.order_type, create_order.time_in_force, create_order.execution_instructions).template get<protocol::json::OrderPriceType>();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("contract_code":"{}",)"
      R"("client_order_id":"{}",)"
      R"("direction":"{}",)"
      R"("order_price_type":"{}",)"
      R"("volume":"{}")"sv,
      create_order.symbol,
      request_id,
      direction.as_raw_text(),
      order_price_type.as_raw_text(),
      Decimal{create_order.quantity, ref_data.quantity.precision});
  if (create_order.position_effect != PositionEffect{}) {
    auto offset = map(create_order.position_effect).template get<protocol::json::Offset>();
    fmt::format_to(std::back_inserter(buffer), R"(,"offset":"{}")"sv, offset.as_raw_text());
  }
  if (!std::isnan(create_order.price)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"price":"{}")"sv, Decimal{create_order.price, ref_data.price.precision});
  }
  if (!std::isnan(create_order.leverage)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"lever_rate":{})"sv, create_order.leverage);
  } else {
    fmt::format_to(std::back_inserter(buffer), R"(,"lever_rate":1)"sv);  // XXX FIXME TODO is this correct ???
  }
  fmt::format_to(std::back_inserter(buffer), R"(}})"sv);
  return buffer;
}

std::string_view Encoder::cancel_order(
    std::string &buffer,
    CancelOrder const &,
    server::oms::Order const &order,
    server::oms::RefData const &,
    [[maybe_unused]] std::string_view const &request_id,
    [[maybe_unused]] std::string_view const &previous_request_id) {
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("contract_code":"{}")"sv,
      order.symbol);
  if (std::empty(order.external_order_id)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"client_order_id":"{}")"sv, order.client_order_id);
  } else {
    fmt::format_to(std::back_inserter(buffer), R"(,"order_id":"{}")"sv, order.external_order_id);
  }
  fmt::format_to(std::back_inserter(buffer), R"(}})"sv);
  return buffer;
}

std::string_view Encoder::cancel_all_orders(
    std::string &buffer, CancelAllOrders const &, [[maybe_unused]] std::string_view const &request_id, std::string_view const &symbol) {
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("contract_code":"{}")"
      R"(}})"sv,
      symbol);
  return buffer;
}

// WS

std::string_view Encoder::create_order_ws(
    std::string &buffer,
    CreateOrder const &create_order,
    server::oms::Order const &,
    server::oms::RefData const &ref_data,
    std::string_view const &request_id,
    roq::MarginMode margin_mode) {
  auto op = [&]() -> std::string_view {
    switch (margin_mode) {
      using enum roq::MarginMode;
      case UNDEFINED:
        break;
      case ISOLATED:
        return "create_order"sv;
      case CROSS:
        return "create_cross_order"sv;
      case PORTFOLIO:
        break;
    }
    log::fatal("Unexpected"sv);
  }();
  buffer.clear();
  auto direction = map(create_order.side).template get<protocol::json::Direction>();
  auto order_price_type =
      map(create_order.order_type, create_order.time_in_force, create_order.execution_instructions).template get<protocol::json::OrderPriceType>();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("op":"{}",)"
      R"("cid":"{}:{}:1:0",)"
      R"("data":{{)"
      R"("contract_code":"{}",)"
      R"("client_order_id":"{}",)"
      R"("direction":"{}",)"
      R"("order_price_type":"{}",)"
      R"("volume":"{}")"sv,
      op,
      OP_CREATE_ORDER,
      request_id,
      create_order.symbol,
      request_id,
      direction.as_raw_text(),
      order_price_type.as_raw_text(),
      Decimal{create_order.quantity, ref_data.quantity.precision});
  if (create_order.position_effect != PositionEffect{}) {
    auto offset = map(create_order.position_effect).template get<protocol::json::Offset>();
    fmt::format_to(std::back_inserter(buffer), R"(,"offset":"{}")"sv, offset.as_raw_text());
  }
  if (!std::isnan(create_order.price)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"price":"{}")"sv, Decimal{create_order.price, ref_data.price.precision});
  }
  if (!std::isnan(create_order.leverage)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"lever_rate":{})"sv, create_order.leverage);
  } else {
    fmt::format_to(std::back_inserter(buffer), R"(,"lever_rate":1)"sv);  // XXX FIXME TODO is this correct ???
  }
  fmt::format_to(
      std::back_inserter(buffer),
      R"(}})"
      R"(}})"sv);
  return buffer;
}

std::string_view Encoder::cancel_order_ws(
    std::string &buffer,
    CancelOrder const &cancel_order,
    server::oms::Order const &order,
    server::oms::RefData const &,
    std::string_view const &request_id,
    [[maybe_unused]] std::string_view const &previous_request_id,
    roq::MarginMode margin_mode) {
  auto op = [&]() -> std::string_view {
    switch (margin_mode) {
      using enum roq::MarginMode;
      case UNDEFINED:
        break;
      case ISOLATED:
        return "cancel"sv;
      case CROSS:
        return "cross_cancel"sv;
      case PORTFOLIO:
        break;
    }
    log::fatal("Unexpected"sv);
  }();
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("op":"{}",)"
      R"("cid":"{}:{}:{}:0",)"
      R"("data":{{)"
      R"("contract_code":"{}")"sv,
      op,
      OP_CANCEL_ORDER,
      request_id,
      cancel_order.version,
      order.symbol);
  if (std::empty(order.external_order_id)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"client_order_id":"{}")"sv, order.client_order_id);
  } else {
    fmt::format_to(std::back_inserter(buffer), R"(,"order_id":"{}")"sv, order.external_order_id);
  }
  fmt::format_to(
      std::back_inserter(buffer),
      R"(}})"
      R"(}})"sv);
  return buffer;
}

std::string_view Encoder::cancel_all_orders_ws(
    std::string &buffer, CancelAllOrders const &, std::string_view const &request_id, std::string_view const &symbol, roq::MarginMode margin_mode) {
  auto op = [&]() -> std::string_view {
    switch (margin_mode) {
      using enum roq::MarginMode;
      case UNDEFINED:
        break;
      case ISOLATED:
        return "cancelall"sv;
      case CROSS:
        return "cross_cancelall"sv;
      case PORTFOLIO:
        break;
    }
    log::fatal("Unexpected"sv);
  }();
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("op":"{}",)"
      R"("cid":"{}:{}:0:1",)"
      R"("data":{{)"
      R"("contract_code":"{}")"
      R"(}})"
      R"(}})"sv,
      op,
      OP_CANCEL_ALL_ORDERS,
      request_id,
      symbol);
  return buffer;
}

std::tuple<RequestType, std::string_view, uint32_t, bool> Encoder::split_cid(std::string_view const &cid) {
  assert(!std::empty(cid));
  auto pos_1 = cid.find(':');
  if (pos_1 != std::string_view::npos) {
    auto op = cid.substr(0, pos_1);
    auto request_type = [&]() -> RequestType {
      auto op_2 = utils::hash::FNV::compute(op);
      switch (op_2) {
        case utils::hash::FNV::compute(OP_CREATE_ORDER):
          return RequestType::CREATE_ORDER;
        case utils::hash::FNV::compute(OP_CANCEL_ORDER):
          return RequestType::CANCEL_ORDER;
      }
      return {};
    }();
    ++pos_1;
    auto pos_2 = cid.find(':', pos_1);
    if (pos_2 != std::string_view::npos) {
      auto request_id = cid.substr(pos_1, pos_2 - pos_1);
      ++pos_2;
      auto pos_3 = cid.find(':', pos_2);
      auto version = cid.substr(pos_2, pos_3 - pos_2);
      auto version_2 = utils::charconv::from_chars<uint32_t>(version);
      ++pos_3;
      auto multiple = cid[pos_3] == '1';
      return {
          request_type,
          request_id,
          version_2,
          multiple,
      };
    }
  }
  return {};
}

// --- v5 ---

// REST

std::string_view Encoder::create_order_v5(
    std::string &buffer,
    CreateOrder const &create_order,
    server::oms::Order const &,
    server::oms::RefData const &ref_data,
    std::string_view const &request_id,
    roq::MarginMode default_margin_mode) {
  buffer.clear();
  auto margin_mode = [&]() -> protocol::json::MarginMode {
    if (create_order.margin_mode == roq::MarginMode{}) {
      return map(default_margin_mode).template get<protocol::json::MarginMode>();
    }
    return map(create_order.margin_mode).template get<protocol::json::MarginMode>();
  }();
  auto side = map(create_order.side).template get<protocol::json::Direction>();
  auto type = map(create_order.order_type, create_order.execution_instructions).template get<protocol::json::OrderType>();
  auto reduce_only = create_order.execution_instructions.has(ExecutionInstruction::DO_NOT_INCREASE);
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("contract_code":"{}",)"
      R"("margin_mode":"{}",)"
      R"("client_order_id":"{}",)"
      R"("side":"{}",)"
      R"("type":"{}",)"
      R"("volume":"{}",)"
      R"("reduce_only":{})"sv,
      create_order.symbol,
      margin_mode.as_raw_text(),
      request_id,
      side.as_raw_text(),
      type.as_raw_text(),
      Decimal{create_order.quantity, ref_data.quantity.precision},
      reduce_only ? 1 : 0);
  if (create_order.order_type != roq::OrderType::MARKET && create_order.time_in_force != roq::TimeInForce{}) {
    auto time_in_force = map(create_order.time_in_force).template get<protocol::json::TimeInForce>();
    fmt::format_to(std::back_inserter(buffer), R"(,"time_in_force":"{}")"sv, time_in_force.as_raw_text());
  }
  if (create_order.position_effect != PositionEffect{}) {
    auto position_side = map(create_order.position_effect).template get<protocol::json::PositionSide>();
    fmt::format_to(std::back_inserter(buffer), R"(,"position_side":"{}")"sv, position_side.as_raw_text());
  }
  if (!std::isnan(create_order.price)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"price":"{}")"sv, Decimal{create_order.price, ref_data.price.precision});
  }
  fmt::format_to(std::back_inserter(buffer), R"(}})"sv);
  return buffer;
}

// XXX FIXME TODO cancel_order_v5 (it's unchanged)

// WS

// {"op":"create_cross_batchorder","cid":"P:577023702256844801:1","data":{"orders_data":[{"op":"place_order","cid":"P:577024310751350983:1","data":{"contract_code":"ETH-USDT","margin_mode":"cross","client_order_id":"577024310751350983","side":"buy","type":"limit","volume":"1","reduce_only":0,"time_in_force":"gtc","position_side":"long","price":"1000.00"},{"op":"place_order","cid":"P:577024310751350984:1","data":{"contract_code":"ETH-USDT","margin_mode":"cross","client_order_id":"577024310751350984","side":"buy","type":"limit","volume":"1","reduce_only":0,"time_in_force":"gtc","position_side":"long","price":"1000.00"}]}

std::string_view Encoder::batch_order_ws_v5(std::string &buffer, server::oms::Batch const &batch, roq::MarginMode default_margin_mode) {
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("op":"place_batch_orders",)"
      R"("cid":"{}:{}:1:1",)"
      R"("data":[)"sv,
      OP_CREATE_ORDER,
      batch.request_id);
  for (auto &item : batch.create_request) {
    auto &[order, ref_data, create_order, request_id] = item;
    if (!std::empty(buffer) && buffer.back() != '[') {
      fmt::format_to(std::back_inserter(buffer), R"(,)"sv);
    }
    auto margin_mode = [&]() -> protocol::json::MarginMode {
      if (create_order.margin_mode == roq::MarginMode{}) {
        return map(default_margin_mode).template get<protocol::json::MarginMode>();
      }
      return map(create_order.margin_mode).template get<protocol::json::MarginMode>();
    }();
    auto side = map(create_order.side).template get<protocol::json::Direction>();
    auto type = map(create_order.order_type, create_order.execution_instructions).template get<protocol::json::OrderType>();
    auto reduce_only = create_order.execution_instructions.has(ExecutionInstruction::DO_NOT_INCREASE);
    fmt::format_to(
        std::back_inserter(buffer),
        R"({{)"
        R"("contract_code":"{}",)"
        R"("margin_mode":"{}",)"
        R"("client_order_id":"{}",)"
        R"("side":"{}",)"
        R"("type":"{}",)"
        R"("volume":"{}",)"
        R"("reduce_only":{})"sv,
        create_order.symbol,
        margin_mode.as_raw_text(),
        request_id,
        side.as_raw_text(),
        type.as_raw_text(),
        Decimal{create_order.quantity, ref_data.quantity.precision},
        reduce_only ? 1 : 0);
    if (create_order.order_type != roq::OrderType::MARKET && create_order.time_in_force != roq::TimeInForce{}) {
      auto time_in_force = map(create_order.time_in_force).template get<protocol::json::TimeInForce>();
      fmt::format_to(std::back_inserter(buffer), R"(,"time_in_force":"{}")"sv, time_in_force.as_raw_text());
    }
    if (create_order.position_effect != PositionEffect{}) {
      auto position_side = map(create_order.position_effect).template get<protocol::json::PositionSide>();
      fmt::format_to(std::back_inserter(buffer), R"(,"position_side":"{}")"sv, position_side.as_raw_text());
    }
    if (!std::isnan(create_order.price)) {
      fmt::format_to(std::back_inserter(buffer), R"(,"price":"{}")"sv, Decimal{create_order.price, ref_data.price.precision});
    }
    fmt::format_to(std::back_inserter(buffer), R"(}})"sv);
  }
  fmt::format_to(
      std::back_inserter(buffer),
      R"(])"
      R"(}})"sv);
  return buffer;
}

std::string_view Encoder::create_order_ws_v5(
    std::string &buffer,
    CreateOrder const &create_order,
    server::oms::Order const &,
    server::oms::RefData const &ref_data,
    std::string_view const &request_id,
    roq::MarginMode default_margin_mode) {
  buffer.clear();
  auto margin_mode = [&]() -> protocol::json::MarginMode {
    if (create_order.margin_mode == roq::MarginMode{}) {
      return map(default_margin_mode).template get<protocol::json::MarginMode>();
    }
    return map(create_order.margin_mode).template get<protocol::json::MarginMode>();
  }();
  auto side = map(create_order.side).template get<protocol::json::Direction>();
  auto type = map(create_order.order_type, create_order.execution_instructions).template get<protocol::json::OrderType>();
  auto reduce_only = create_order.execution_instructions.has(ExecutionInstruction::DO_NOT_INCREASE);
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("op":"place_order",)"
      R"("cid":"{}:{}:1:0",)"
      R"("data":{{)"
      R"("contract_code":"{}",)"
      R"("margin_mode":"{}",)"
      R"("client_order_id":"{}",)"
      R"("side":"{}",)"
      R"("type":"{}",)"
      R"("volume":"{}",)"
      R"("reduce_only":{})"sv,
      OP_CREATE_ORDER,
      request_id,
      create_order.symbol,
      margin_mode.as_raw_text(),
      request_id,
      side.as_raw_text(),
      type.as_raw_text(),
      Decimal{create_order.quantity, ref_data.quantity.precision},
      reduce_only ? 1 : 0);
  if (create_order.order_type != roq::OrderType::MARKET && create_order.time_in_force != roq::TimeInForce{}) {
    auto time_in_force = map(create_order.time_in_force).template get<protocol::json::TimeInForce>();
    fmt::format_to(std::back_inserter(buffer), R"(,"time_in_force":"{}")"sv, time_in_force.as_raw_text());
  }
  if (create_order.position_effect != PositionEffect{}) {
    auto position_side = map(create_order.position_effect).template get<protocol::json::PositionSide>();
    fmt::format_to(std::back_inserter(buffer), R"(,"position_side":"{}")"sv, position_side.as_raw_text());
  }
  if (!std::isnan(create_order.price)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"price":"{}")"sv, Decimal{create_order.price, ref_data.price.precision});
  }
  fmt::format_to(
      std::back_inserter(buffer),
      R"(}})"
      R"(}})"sv);
  return buffer;
}

std::string_view Encoder::cancel_order_ws_v5(
    std::string &buffer,
    CancelOrder const &cancel_order,
    server::oms::Order const &order,
    server::oms::RefData const &,
    std::string_view const &request_id,
    [[maybe_unused]] std::string_view const &previous_request_id) {
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("op":"cancel_order",)"
      R"("cid":"{}:{}:{}:0",)"
      R"("data":{{)"
      R"("contract_code":"{}")"sv,
      OP_CANCEL_ORDER,
      request_id,
      cancel_order.version,
      order.symbol);
  if (std::empty(order.external_order_id)) {
    fmt::format_to(std::back_inserter(buffer), R"(,"client_order_id":"{}")"sv, order.client_order_id);
  } else {
    fmt::format_to(std::back_inserter(buffer), R"(,"order_id":"{}")"sv, order.external_order_id);
  }
  fmt::format_to(
      std::back_inserter(buffer),
      R"(}})"
      R"(}})"sv);
  return buffer;
}

std::string_view Encoder::cancel_all_orders_ws_v5(
    std::string &buffer, CancelAllOrders const &, std::string_view const &request_id, std::string_view const &symbol) {
  buffer.clear();
  fmt::format_to(
      std::back_inserter(buffer),
      R"({{)"
      R"("op":"cancel_all_orders",)"
      R"("cid":"{}:{}:0:1",)"
      R"("data":{{)"
      R"("contract_code":"{}")"
      R"(}})"
      R"(}})"sv,
      OP_CANCEL_ALL_ORDERS,
      request_id,
      symbol);
  return buffer;
}

}  // namespace json
}  // namespace protocol
}  // namespace htx_futures
}  // namespace roq
