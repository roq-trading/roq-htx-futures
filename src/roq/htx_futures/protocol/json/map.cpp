/* Copyright (c) 2017-2027, Hans Erik Thrane */

#include "roq/htx_futures/protocol/json/map.hpp"

#include "roq/server/tools/log_once.hpp"

using namespace std::literals;

namespace roq {

namespace {
template <typename... Args>
using Helper = detail::MapHelper<Args...>;
}

// htx_futures ==> roq

// int32_t ==> roq::Error

template <>
template <>
constexpr Helper<int32_t, std::string_view>::operator std::optional<roq::Error>() const {
  auto &[value, description] = args_;
  switch (value) {
    case 0:
      return Error::UNDEFINED;
    case 200:
      return Error::UNDEFINED;
    case 1'041:  // The amount has exceeded the limit (580000 Cont), please modify and place order again.
      return Error::INSUFFICIENT_FUNDS;
    case 1'047:  // "Insufficient margin available.
      return Error::INSUFFICIENT_FUNDS;
    case 1'071:  // Repeated cancellation. Your order has been canceled.
      return Error::TOO_LATE_TO_MODIFY_OR_CANCEL;
  }
  static server::tools::LogOnce LOG_ONCE{"error_code"sv};
  LOG_ONCE(description, value);
  return Error::UNKNOWN;
}

static_assert(Helper{int32_t{0}, ""sv} == roq::Error::UNDEFINED);
static_assert(Helper{int32_t{200}, ""sv} == roq::Error::UNDEFINED);
static_assert(Helper{int32_t{1'041}, ""sv} == roq::Error::INSUFFICIENT_FUNDS);
static_assert(Helper{int32_t{1'047}, ""sv} == roq::Error::INSUFFICIENT_FUNDS);
static_assert(Helper{int32_t{1'071}, ""sv} == roq::Error::TOO_LATE_TO_MODIFY_OR_CANCEL);

template <>
template <>
std::optional<roq::Error> Map<int32_t, std::string_view>::helper() const {
  return Helper{args_};
}

// htx_futures::protocol::json::Direction ==> roq::Side

template <>
template <>
constexpr Helper<htx_futures::protocol::json::Direction>::operator std::optional<roq::Side>() const {
  switch (std::get<0>(args_)) {
    using enum htx_futures::protocol::json::Direction::type_t;
    case UNDEFINED_INTERNAL:
      return roq::Side::UNDEFINED;
    case UNKNOWN_INTERNAL:
      return roq::Side::UNDEFINED;
    case BUY:
      return roq::Side::BUY;
    case SELL:
      return roq::Side::SELL;
  }
  return {};
}

static_assert(Helper{htx_futures::protocol::json::Direction{htx_futures::protocol::json::Direction::UNDEFINED_INTERNAL}} == roq::Side::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::Direction{htx_futures::protocol::json::Direction::BUY}} == roq::Side::BUY);
static_assert(Helper{htx_futures::protocol::json::Direction{htx_futures::protocol::json::Direction::SELL}} == roq::Side::SELL);

template <>
template <>
std::optional<roq::Side> Map<htx_futures::protocol::json::Direction>::helper() const {
  return Helper{args_};
}

// htx_futures::protocol::json::Event ==> roq::UpdateType

template <>
template <>
constexpr Helper<htx_futures::protocol::json::Event>::operator std::optional<roq::UpdateType>() const {
  switch (std::get<0>(args_)) {
    using enum htx_futures::protocol::json::Event::type_t;
    case UNDEFINED_INTERNAL:
      return roq::UpdateType::UNDEFINED;
    case UNKNOWN_INTERNAL:
      return roq::UpdateType::UNDEFINED;
    case INIT:
      return roq::UpdateType::SNAPSHOT;
    case SNAPSHOT:
      return roq::UpdateType::SNAPSHOT;
    case UPDATE:
      return roq::UpdateType::INCREMENTAL;
    case SETTLEMENT:
      return roq::UpdateType::INCREMENTAL;
    case ORDER_OPEN:
      return roq::UpdateType::INCREMENTAL;
    case ORDER_CANCEL:
      return roq::UpdateType::INCREMENTAL;
    case ORDER_MATCH:
      return roq::UpdateType::INCREMENTAL;
    case ORDER_CLOSE:
      return roq::UpdateType::INCREMENTAL;
    case CONTRACT_SYSTEM:
      return roq::UpdateType::INCREMENTAL;
    case CONTRACT_TRANSFER:
      return roq::UpdateType::INCREMENTAL;
  }
  return {};
}

static_assert(Helper{htx_futures::protocol::json::Event{htx_futures::protocol::json::Event::UNDEFINED_INTERNAL}} == roq::UpdateType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::Event{htx_futures::protocol::json::Event::INIT}} == roq::UpdateType::SNAPSHOT);
static_assert(Helper{htx_futures::protocol::json::Event{htx_futures::protocol::json::Event::SNAPSHOT}} == roq::UpdateType::SNAPSHOT);
static_assert(Helper{htx_futures::protocol::json::Event{htx_futures::protocol::json::Event::UPDATE}} == roq::UpdateType::INCREMENTAL);
static_assert(Helper{htx_futures::protocol::json::Event{htx_futures::protocol::json::Event::SETTLEMENT}} == roq::UpdateType::INCREMENTAL);
static_assert(Helper{htx_futures::protocol::json::Event{htx_futures::protocol::json::Event::ORDER_OPEN}} == roq::UpdateType::INCREMENTAL);
static_assert(Helper{htx_futures::protocol::json::Event{htx_futures::protocol::json::Event::ORDER_CANCEL}} == roq::UpdateType::INCREMENTAL);
static_assert(Helper{htx_futures::protocol::json::Event{htx_futures::protocol::json::Event::ORDER_MATCH}} == roq::UpdateType::INCREMENTAL);
static_assert(Helper{htx_futures::protocol::json::Event{htx_futures::protocol::json::Event::ORDER_CLOSE}} == roq::UpdateType::INCREMENTAL);
static_assert(Helper{htx_futures::protocol::json::Event{htx_futures::protocol::json::Event::CONTRACT_SYSTEM}} == roq::UpdateType::INCREMENTAL);
static_assert(Helper{htx_futures::protocol::json::Event{htx_futures::protocol::json::Event::CONTRACT_TRANSFER}} == roq::UpdateType::INCREMENTAL);

template <>
template <>
std::optional<roq::UpdateType> Map<htx_futures::protocol::json::Event>::helper() const {
  return Helper{args_};
}

// htx_futures::protocol::json::Event5 ==> roq::UpdateType

template <>
template <>
constexpr Helper<htx_futures::protocol::json::Event5>::operator std::optional<roq::UpdateType>() const {
  switch (std::get<0>(args_)) {
    using enum htx_futures::protocol::json::Event5::type_t;
    case UNDEFINED_INTERNAL:
      return roq::UpdateType::UNDEFINED;
    case UNKNOWN_INTERNAL:
      return roq::UpdateType::UNDEFINED;
    case SNAPSHOT:
      return roq::UpdateType::SNAPSHOT;
    case CREATE_ORDER:
      return roq::UpdateType::INCREMENTAL;
    case CANCEL_ORDER:
      return roq::UpdateType::INCREMENTAL;
    case FILLED:
      return roq::UpdateType::INCREMENTAL;
    case FUNDING_FEE:
      return roq::UpdateType::INCREMENTAL;
    case SET_LEVERAGE:
      return roq::UpdateType::INCREMENTAL;
  }
  return {};
}

static_assert(Helper{htx_futures::protocol::json::Event5{htx_futures::protocol::json::Event5::UNDEFINED_INTERNAL}} == roq::UpdateType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::Event5{htx_futures::protocol::json::Event5::SNAPSHOT}} == roq::UpdateType::SNAPSHOT);
static_assert(Helper{htx_futures::protocol::json::Event5{htx_futures::protocol::json::Event5::CREATE_ORDER}} == roq::UpdateType::INCREMENTAL);
static_assert(Helper{htx_futures::protocol::json::Event5{htx_futures::protocol::json::Event5::CANCEL_ORDER}} == roq::UpdateType::INCREMENTAL);
static_assert(Helper{htx_futures::protocol::json::Event5{htx_futures::protocol::json::Event5::FILLED}} == roq::UpdateType::INCREMENTAL);
static_assert(Helper{htx_futures::protocol::json::Event5{htx_futures::protocol::json::Event5::FUNDING_FEE}} == roq::UpdateType::INCREMENTAL);
static_assert(Helper{htx_futures::protocol::json::Event5{htx_futures::protocol::json::Event5::SET_LEVERAGE}} == roq::UpdateType::INCREMENTAL);

template <>
template <>
std::optional<roq::UpdateType> Map<htx_futures::protocol::json::Event5>::helper() const {
  return Helper{args_};
}

// htx_futures::protocol::json::MarginMode ==> roq::MarginMode

template <>
template <>
constexpr Helper<htx_futures::protocol::json::MarginMode>::operator std::optional<roq::MarginMode>() const {
  switch (std::get<0>(args_)) {
    using enum htx_futures::protocol::json::MarginMode::type_t;
    case UNDEFINED_INTERNAL:
      return roq::MarginMode::UNDEFINED;
    case UNKNOWN_INTERNAL:
      return roq::MarginMode::UNDEFINED;
    case ISOLATED:
      return roq::MarginMode::ISOLATED;
    case CROSS:
      return roq::MarginMode::CROSS;
  }
  return {};
}

static_assert(Helper{htx_futures::protocol::json::MarginMode{htx_futures::protocol::json::MarginMode::UNDEFINED_INTERNAL}} == roq::MarginMode::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::MarginMode{htx_futures::protocol::json::MarginMode::ISOLATED}} == roq::MarginMode::ISOLATED);
static_assert(Helper{htx_futures::protocol::json::MarginMode{htx_futures::protocol::json::MarginMode::CROSS}} == roq::MarginMode::CROSS);

template <>
template <>
std::optional<roq::MarginMode> Map<htx_futures::protocol::json::MarginMode>::helper() const {
  return Helper{args_};
}

// htx_futures::protocol::json::Offset ==> roq::PositionEffect

template <>
template <>
constexpr Helper<htx_futures::protocol::json::Offset>::operator std::optional<roq::PositionEffect>() const {
  switch (std::get<0>(args_)) {
    using enum htx_futures::protocol::json::Offset::type_t;
    case UNDEFINED_INTERNAL:
      return roq::PositionEffect::UNDEFINED;
    case UNKNOWN_INTERNAL:
      return roq::PositionEffect::UNDEFINED;
    case OPEN:
      return roq::PositionEffect::OPEN;
    case CLOSE:
      return roq::PositionEffect::CLOSE;
    case BOTH:
      return roq::PositionEffect::UNDEFINED;
  }
  return {};
}

static_assert(Helper{htx_futures::protocol::json::Offset{htx_futures::protocol::json::Offset::UNDEFINED_INTERNAL}} == roq::PositionEffect::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::Offset{htx_futures::protocol::json::Offset::OPEN}} == roq::PositionEffect::OPEN);
static_assert(Helper{htx_futures::protocol::json::Offset{htx_futures::protocol::json::Offset::CLOSE}} == roq::PositionEffect::CLOSE);
static_assert(Helper{htx_futures::protocol::json::Offset{htx_futures::protocol::json::Offset::BOTH}} == roq::PositionEffect::UNDEFINED);

template <>
template <>
std::optional<roq::PositionEffect> Map<htx_futures::protocol::json::Offset>::helper() const {
  return Helper{args_};
}

// htx_futures::protocol::json::OrderPriceType ==> roq::OrderType

template <>
template <>
constexpr Helper<htx_futures::protocol::json::OrderPriceType>::operator std::optional<roq::OrderType>() const {
  switch (std::get<0>(args_)) {
    using enum htx_futures::protocol::json::OrderPriceType::type_t;
    case UNDEFINED_INTERNAL:
      return roq::OrderType::UNDEFINED;
    case UNKNOWN_INTERNAL:
      return roq::OrderType::UNDEFINED;
    case MARKET:
      return roq::OrderType::MARKET;
    case LIMIT:
      return roq::OrderType::LIMIT;
    case OPPONENT:
      return roq::OrderType::UNDEFINED;
    case POST_ONLY:
      return roq::OrderType::LIMIT;
    case OPTIMAL_5:
      return roq::OrderType::UNDEFINED;
    case OPTIMAL_10:
      return roq::OrderType::UNDEFINED;
    case OPTIMAL_20:
      return roq::OrderType::UNDEFINED;
    case IOC:
      return roq::OrderType::LIMIT;
    case FOK:
      return roq::OrderType::LIMIT;
    case OPPONENT_IOC:
      return roq::OrderType::UNDEFINED;
    case OPTIMAL_5_IOC:
      return roq::OrderType::UNDEFINED;
    case OPTIMAL_10_IOC:
      return roq::OrderType::UNDEFINED;
    case OPTIMAL_20_IOC:
      return roq::OrderType::UNDEFINED;
    case OPPONENT_FOK:
      return roq::OrderType::UNDEFINED;
    case OPTIMAL_5_FOK:
      return roq::OrderType::UNDEFINED;
    case OPTIMAL_10_FOK:
      return roq::OrderType::UNDEFINED;
    case OPTIMAL_20_FOK:
      return roq::OrderType::UNDEFINED;
  }
  return {};
}

static_assert(
    Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::UNDEFINED_INTERNAL}} == roq::OrderType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::MARKET}} == roq::OrderType::MARKET);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::LIMIT}} == roq::OrderType::LIMIT);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::OPPONENT}} == roq::OrderType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::POST_ONLY}} == roq::OrderType::LIMIT);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::OPTIMAL_5}} == roq::OrderType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::OPTIMAL_10}} == roq::OrderType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::OPTIMAL_20}} == roq::OrderType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::IOC}} == roq::OrderType::LIMIT);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::FOK}} == roq::OrderType::LIMIT);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::OPPONENT_IOC}} == roq::OrderType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::OPTIMAL_5_IOC}} == roq::OrderType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::OPTIMAL_10_IOC}} == roq::OrderType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::OPTIMAL_20_IOC}} == roq::OrderType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::OPPONENT_FOK}} == roq::OrderType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::OPTIMAL_5_FOK}} == roq::OrderType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::OPTIMAL_10_FOK}} == roq::OrderType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::OPTIMAL_20_FOK}} == roq::OrderType::UNDEFINED);

template <>
template <>
std::optional<roq::OrderType> Map<htx_futures::protocol::json::OrderPriceType>::helper() const {
  return Helper{args_};
}

// htx_futures::protocol::json::OrderState ==> roq::OrderStatus

template <>
template <>
constexpr Helper<htx_futures::protocol::json::OrderState>::operator std::optional<roq::OrderStatus>() const {
  switch (std::get<0>(args_)) {
    using enum htx_futures::protocol::json::OrderState::type_t;
    case UNDEFINED_INTERNAL:
      return roq::OrderStatus::UNDEFINED;
    case UNKNOWN_INTERNAL:
      return roq::OrderStatus::UNDEFINED;
    case NEW:
      return roq::OrderStatus::WORKING;
    case CANCELED:
      return roq::OrderStatus::CANCELED;
    case FILLED:
      return roq::OrderStatus::COMPLETED;
    case PARTIALLY_CANCELED:
      return roq::OrderStatus::CANCELED;
    case PARTIALLY_FILLED:
      return roq::OrderStatus::WORKING;
  }
  return {};
}

static_assert(Helper{htx_futures::protocol::json::OrderState{htx_futures::protocol::json::OrderState::UNDEFINED_INTERNAL}} == roq::OrderStatus::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::OrderState{htx_futures::protocol::json::OrderState::NEW}} == roq::OrderStatus::WORKING);
static_assert(Helper{htx_futures::protocol::json::OrderState{htx_futures::protocol::json::OrderState::CANCELED}} == roq::OrderStatus::CANCELED);
static_assert(Helper{htx_futures::protocol::json::OrderState{htx_futures::protocol::json::OrderState::FILLED}} == roq::OrderStatus::COMPLETED);
static_assert(Helper{htx_futures::protocol::json::OrderState{htx_futures::protocol::json::OrderState::PARTIALLY_CANCELED}} == roq::OrderStatus::CANCELED);
static_assert(Helper{htx_futures::protocol::json::OrderState{htx_futures::protocol::json::OrderState::PARTIALLY_FILLED}} == roq::OrderStatus::WORKING);

template <>
template <>
std::optional<roq::OrderStatus> Map<htx_futures::protocol::json::OrderState>::helper() const {
  return Helper{args_};
}

// htx_futures::protocol::json::OrderType ==> roq::OrderType

template <>
template <>
constexpr Helper<htx_futures::protocol::json::OrderType>::operator std::optional<roq::OrderType>() const {
  switch (std::get<0>(args_)) {
    using enum htx_futures::protocol::json::OrderType::type_t;
    case UNDEFINED_INTERNAL:
      return roq::OrderType::UNDEFINED;
    case UNKNOWN_INTERNAL:
      return roq::OrderType::UNDEFINED;
    case MARKET:
      return roq::OrderType::MARKET;
    case LIMIT:
      return roq::OrderType::LIMIT;
    case POST_ONLY:
      return roq::OrderType::LIMIT;
  }
  return {};
}

static_assert(Helper{htx_futures::protocol::json::OrderType{htx_futures::protocol::json::OrderType::UNDEFINED_INTERNAL}} == roq::OrderType::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::OrderType{htx_futures::protocol::json::OrderType::MARKET}} == roq::OrderType::MARKET);
static_assert(Helper{htx_futures::protocol::json::OrderType{htx_futures::protocol::json::OrderType::LIMIT}} == roq::OrderType::LIMIT);
static_assert(Helper{htx_futures::protocol::json::OrderType{htx_futures::protocol::json::OrderType::POST_ONLY}} == roq::OrderType::LIMIT);

template <>
template <>
std::optional<roq::OrderType> Map<htx_futures::protocol::json::OrderType>::helper() const {
  return Helper{args_};
}

// {htx_futures::protocol::json::PositionSide, htx_futures::protocol::json::Side} ==> roq::PositionEffect

template <>
template <>
constexpr Helper<htx_futures::protocol::json::PositionSide, htx_futures::protocol::json::Side>::operator std::optional<roq::PositionEffect>() const {
  auto &[position_side, side] = args_;
  switch (position_side) {
    using enum htx_futures::protocol::json::PositionSide::type_t;
    case UNDEFINED_INTERNAL:
      return roq::PositionEffect::UNDEFINED;
    case UNKNOWN_INTERNAL:
      return roq::PositionEffect::UNDEFINED;
    case LONG:
      switch (side) {
        using enum htx_futures::protocol::json::Side::type_t;
        case UNDEFINED_INTERNAL:
          return roq::PositionEffect::UNDEFINED;
        case UNKNOWN_INTERNAL:
          return roq::PositionEffect::UNDEFINED;
        case BUY:
          return roq::PositionEffect::OPEN;
        case SELL:
          return roq::PositionEffect::CLOSE;
      }
      break;
    case SHORT:
      switch (side) {
        using enum htx_futures::protocol::json::Side::type_t;
        case UNDEFINED_INTERNAL:
          return roq::PositionEffect::UNDEFINED;
        case UNKNOWN_INTERNAL:
          return roq::PositionEffect::UNDEFINED;
        case BUY:
          return roq::PositionEffect::CLOSE;
        case SELL:
          return roq::PositionEffect::OPEN;
      }
      break;
    case BOTH:
      return roq::PositionEffect::UNDEFINED;
  }
  return {};
}

static_assert(
    Helper{
        htx_futures::protocol::json::PositionSide{htx_futures::protocol::json::PositionSide::UNDEFINED_INTERNAL},
        htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::UNDEFINED_INTERNAL}} == roq::PositionEffect::UNDEFINED);
static_assert(
    Helper{
        htx_futures::protocol::json::PositionSide{htx_futures::protocol::json::PositionSide::UNDEFINED_INTERNAL},
        htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::BUY}} == roq::PositionEffect::UNDEFINED);
static_assert(
    Helper{
        htx_futures::protocol::json::PositionSide{htx_futures::protocol::json::PositionSide::UNDEFINED_INTERNAL},
        htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::SELL}} == roq::PositionEffect::UNDEFINED);
static_assert(
    Helper{
        htx_futures::protocol::json::PositionSide{htx_futures::protocol::json::PositionSide::LONG},
        htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::BUY}} == roq::PositionEffect::OPEN);
static_assert(
    Helper{
        htx_futures::protocol::json::PositionSide{htx_futures::protocol::json::PositionSide::LONG},
        htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::SELL}} == roq::PositionEffect::CLOSE);
static_assert(
    Helper{
        htx_futures::protocol::json::PositionSide{htx_futures::protocol::json::PositionSide::SHORT},
        htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::BUY}} == roq::PositionEffect::CLOSE);
static_assert(
    Helper{
        htx_futures::protocol::json::PositionSide{htx_futures::protocol::json::PositionSide::SHORT},
        htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::SELL}} == roq::PositionEffect::OPEN);
static_assert(
    Helper{
        htx_futures::protocol::json::PositionSide{htx_futures::protocol::json::PositionSide::BOTH},
        htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::BUY}} == roq::PositionEffect::UNDEFINED);
static_assert(
    Helper{
        htx_futures::protocol::json::PositionSide{htx_futures::protocol::json::PositionSide::BOTH},
        htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::SELL}} == roq::PositionEffect::UNDEFINED);

template <>
template <>
std::optional<roq::PositionEffect> Map<htx_futures::protocol::json::PositionSide, htx_futures::protocol::json::Side>::helper() const {
  return Helper{args_};
}

// htx_futures::protocol::json::Role ==> roq::Liquidity

template <>
template <>
constexpr Helper<htx_futures::protocol::json::Role>::operator std::optional<roq::Liquidity>() const {
  switch (std::get<0>(args_)) {
    using enum htx_futures::protocol::json::Role::type_t;
    case UNDEFINED_INTERNAL:
      return roq::Liquidity::UNDEFINED;
    case UNKNOWN_INTERNAL:
      return roq::Liquidity::UNDEFINED;
    case MAKER:
      return roq::Liquidity::MAKER;
    case TAKER:
      return roq::Liquidity::TAKER;
  }
  return {};
}

static_assert(Helper{htx_futures::protocol::json::Role{htx_futures::protocol::json::Role::UNDEFINED_INTERNAL}} == roq::Liquidity::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::Role{htx_futures::protocol::json::Role::MAKER}} == roq::Liquidity::MAKER);
static_assert(Helper{htx_futures::protocol::json::Role{htx_futures::protocol::json::Role::TAKER}} == roq::Liquidity::TAKER);

template <>
template <>
std::optional<roq::Liquidity> Map<htx_futures::protocol::json::Role>::helper() const {
  return Helper{args_};
}

// htx_futures::protocol::json::Side ==> roq::Side

template <>
template <>
constexpr Helper<htx_futures::protocol::json::Side>::operator std::optional<roq::Side>() const {
  switch (std::get<0>(args_)) {
    using enum htx_futures::protocol::json::Side::type_t;
    case UNDEFINED_INTERNAL:
      return roq::Side::UNDEFINED;
    case UNKNOWN_INTERNAL:
      return roq::Side::UNDEFINED;
    case BUY:
      return roq::Side::BUY;
    case SELL:
      return roq::Side::SELL;
  }
  return {};
}

static_assert(Helper{htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::UNDEFINED_INTERNAL}} == roq::Side::UNDEFINED);
static_assert(Helper{htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::BUY}} == roq::Side::BUY);
static_assert(Helper{htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::SELL}} == roq::Side::SELL);

template <>
template <>
std::optional<roq::Side> Map<htx_futures::protocol::json::Side>::helper() const {
  return Helper{args_};
}

// std::int32_t ==> roq::OrderStatus

template <>
template <>
constexpr Helper<std::int32_t>::operator std::optional<roq::OrderStatus>() const {
  switch (std::get<0>(args_)) {
    case 1:  // Ready to submit the orders;
    case 2:  // Ready to submit the orders;
      return roq::OrderStatus::ACCEPTED;
    case 3:  // Have sumbmitted the orders;
    case 4:  // Orders partially matched;
      return roq::OrderStatus::WORKING;
    case 5:  // Orders cancelled with partially matched;
      return roq::OrderStatus::CANCELED;
    case 6:  // Orders fully matched;
      return roq::OrderStatus::COMPLETED;
    case 7:  // Orders cancelled with partially matched;
      return roq::OrderStatus::CANCELED;
  }
  return {};
}

static_assert(Helper{std::int32_t{1}} == roq::OrderStatus::ACCEPTED);
static_assert(Helper{std::int32_t{2}} == roq::OrderStatus::ACCEPTED);
static_assert(Helper{std::int32_t{3}} == roq::OrderStatus::WORKING);
static_assert(Helper{std::int32_t{4}} == roq::OrderStatus::WORKING);
static_assert(Helper{std::int32_t{5}} == roq::OrderStatus::CANCELED);
static_assert(Helper{std::int32_t{6}} == roq::OrderStatus::COMPLETED);
static_assert(Helper{std::int32_t{7}} == roq::OrderStatus::CANCELED);

template <>
template <>
std::optional<roq::OrderStatus> Map<std::int32_t>::helper() const {
  return Helper{args_};
}
// roq ==> htx_futures::json

// roq::MarginMode ==> htx_futures::protocol::json::MarginMode

template <>
template <>
constexpr Helper<roq::MarginMode>::operator std::optional<htx_futures::protocol::json::MarginMode>() const {
  switch (std::get<0>(args_)) {
    using enum roq::MarginMode;
    case UNDEFINED:
      return htx_futures::protocol::json::MarginMode::UNDEFINED_INTERNAL;
    case ISOLATED:
      return htx_futures::protocol::json::MarginMode::ISOLATED;
    case CROSS:
      return htx_futures::protocol::json::MarginMode::CROSS;
    case PORTFOLIO:
      break;
  }
  return {};
}

static_assert(Helper{roq::MarginMode::UNDEFINED} == htx_futures::protocol::json::MarginMode{htx_futures::protocol::json::MarginMode::UNDEFINED_INTERNAL});
static_assert(Helper{roq::MarginMode::ISOLATED} == htx_futures::protocol::json::MarginMode{htx_futures::protocol::json::MarginMode::ISOLATED});
static_assert(Helper{roq::MarginMode::CROSS} == htx_futures::protocol::json::MarginMode{htx_futures::protocol::json::MarginMode::CROSS});

template <>
template <>
std::optional<htx_futures::protocol::json::MarginMode> Map<roq::MarginMode>::helper() const {
  return Helper{args_};
}

// {roq::OrderType, Mask<roq::ExecutionInstruction>} ==> htx_futures::protocol::json::OrderType

template <>
template <>
constexpr Helper<roq::OrderType, Mask<roq::ExecutionInstruction>>::operator std::optional<htx_futures::protocol::json::OrderType>() const {
  auto &[order_type, execution_instructions] = args_;
  switch (std::get<0>(args_)) {
    using enum roq::OrderType;
    case UNDEFINED:
      return htx_futures::protocol::json::OrderType::UNDEFINED_INTERNAL;
    case MARKET:
      return htx_futures::protocol::json::OrderType::MARKET;
    case LIMIT:
      if (execution_instructions.has(ExecutionInstruction::PARTICIPATE_DO_NOT_INITIATE)) {
        return htx_futures::protocol::json::OrderType::POST_ONLY;
      }
      return htx_futures::protocol::json::OrderType::LIMIT;
  }
  return {};
}

static_assert(
    Helper{roq::OrderType::UNDEFINED, Mask<roq::ExecutionInstruction>{}} ==
    htx_futures::protocol::json::OrderType{htx_futures::protocol::json::OrderType::UNDEFINED_INTERNAL});
static_assert(
    Helper{roq::OrderType::MARKET, Mask<roq::ExecutionInstruction>{}} ==
    htx_futures::protocol::json::OrderType{htx_futures::protocol::json::OrderType::MARKET});
static_assert(
    Helper{roq::OrderType::LIMIT, Mask<roq::ExecutionInstruction>{}} == htx_futures::protocol::json::OrderType{htx_futures::protocol::json::OrderType::LIMIT});
static_assert(
    Helper{roq::OrderType::LIMIT, Mask{ExecutionInstruction::PARTICIPATE_DO_NOT_INITIATE}} ==
    htx_futures::protocol::json::OrderType{htx_futures::protocol::json::OrderType::POST_ONLY});

template <>
template <>
std::optional<htx_futures::protocol::json::OrderType> Map<roq::OrderType, Mask<roq::ExecutionInstruction>>::helper() const {
  return Helper{args_};
}

// {roq::OrderType, roq::TimeInForce} ==> htx_futures::protocol::json::OrderPriceType

template <>
template <>
constexpr Helper<roq::OrderType, roq::TimeInForce, Mask<roq::ExecutionInstruction>>::operator std::optional<htx_futures::protocol::json::OrderPriceType>()
    const {
  auto &[order_type, time_in_force, execution_instructions] = args_;
  switch (order_type) {
    using enum roq::OrderType;
    case UNDEFINED:
      return htx_futures::protocol::json::OrderPriceType::UNDEFINED_INTERNAL;
    case MARKET:
      return htx_futures::protocol::json::OrderPriceType::MARKET;
    case LIMIT:
      if (execution_instructions.has(ExecutionInstruction::PARTICIPATE_DO_NOT_INITIATE)) {
        return htx_futures::protocol::json::OrderPriceType::POST_ONLY;
      }
      switch (time_in_force) {
        using enum roq::TimeInForce;
        case UNDEFINED:
          return htx_futures::protocol::json::OrderPriceType::LIMIT;
        case GFD:
          break;
        case GTC:
          return htx_futures::protocol::json::OrderPriceType::LIMIT;
        case OPG:
          break;
        case IOC:
          return htx_futures::protocol::json::OrderPriceType::IOC;
        case FOK:
          return htx_futures::protocol::json::OrderPriceType::FOK;
        case GTX:
          break;
        case GTD:
          break;
        case AT_THE_CLOSE:
          break;
        case GOOD_THROUGH_CROSSING:
          break;
        case AT_CROSSING:
          break;
        case GOOD_FOR_TIME:
          break;
        case GFA:
          break;
        case GFM:
          break;
      }
      break;
  }
  return {};
}

static_assert(
    Helper{roq::OrderType::UNDEFINED, roq::TimeInForce::UNDEFINED, Mask<roq::ExecutionInstruction>{}} ==
    htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::UNDEFINED_INTERNAL});
static_assert(
    Helper{roq::OrderType::MARKET, roq::TimeInForce::UNDEFINED, Mask<roq::ExecutionInstruction>{}} ==
    htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::MARKET});
static_assert(
    Helper{roq::OrderType::LIMIT, roq::TimeInForce::UNDEFINED, Mask<roq::ExecutionInstruction>{}} ==
    htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::LIMIT});
static_assert(
    Helper{roq::OrderType::LIMIT, roq::TimeInForce::FOK, Mask<roq::ExecutionInstruction>{}} ==
    htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::FOK});
static_assert(
    Helper{roq::OrderType::LIMIT, roq::TimeInForce::IOC, Mask<roq::ExecutionInstruction>{}} ==
    htx_futures::protocol::json::OrderPriceType{htx_futures::protocol::json::OrderPriceType::IOC});

template <>
template <>
std::optional<htx_futures::protocol::json::OrderPriceType> Map<roq::OrderType, roq::TimeInForce, Mask<roq::ExecutionInstruction>>::helper() const {
  return Helper{args_};
}

// roq::PositionEffect ==> htx_futures::protocol::json::Offset

template <>
template <>
constexpr Helper<roq::PositionEffect>::operator std::optional<htx_futures::protocol::json::Offset>() const {
  switch (std::get<0>(args_)) {
    using enum roq::PositionEffect;
    case UNDEFINED:
      return htx_futures::protocol::json::Offset::UNDEFINED_INTERNAL;
    case OPEN:
      return htx_futures::protocol::json::Offset::OPEN;
    case CLOSE:
      return htx_futures::protocol::json::Offset::CLOSE;
  }
  return {};
}

static_assert(Helper{roq::PositionEffect::UNDEFINED} == htx_futures::protocol::json::Offset{htx_futures::protocol::json::Offset::UNDEFINED_INTERNAL});
static_assert(Helper{roq::PositionEffect::OPEN} == htx_futures::protocol::json::Offset{htx_futures::protocol::json::Offset::OPEN});
static_assert(Helper{roq::PositionEffect::CLOSE} == htx_futures::protocol::json::Offset{htx_futures::protocol::json::Offset::CLOSE});

template <>
template <>
std::optional<htx_futures::protocol::json::Offset> Map<roq::PositionEffect>::helper() const {
  return Helper{args_};
}

// roq::PositionEffect ==> htx_futures::protocol::json::PositionSide

template <>
template <>
constexpr Helper<roq::PositionEffect>::operator std::optional<htx_futures::protocol::json::PositionSide>() const {
  switch (std::get<0>(args_)) {
    using enum roq::PositionEffect;
    case UNDEFINED:
      return htx_futures::protocol::json::PositionSide::UNDEFINED_INTERNAL;
    case OPEN:
      return htx_futures::protocol::json::PositionSide::LONG;
    case CLOSE:
      return htx_futures::protocol::json::PositionSide::SHORT;
  }
  return {};
}

static_assert(
    Helper{roq::PositionEffect::UNDEFINED} == htx_futures::protocol::json::PositionSide{htx_futures::protocol::json::PositionSide::UNDEFINED_INTERNAL});
static_assert(Helper{roq::PositionEffect::OPEN} == htx_futures::protocol::json::PositionSide{htx_futures::protocol::json::PositionSide::LONG});
static_assert(Helper{roq::PositionEffect::CLOSE} == htx_futures::protocol::json::PositionSide{htx_futures::protocol::json::PositionSide::SHORT});

template <>
template <>
std::optional<htx_futures::protocol::json::PositionSide> Map<roq::PositionEffect>::helper() const {
  return Helper{args_};
}

// roq::Side ==> htx_futures::protocol::json::Direction

template <>
template <>
constexpr Helper<roq::Side>::operator std::optional<htx_futures::protocol::json::Direction>() const {
  switch (std::get<0>(args_)) {
    using enum roq::Side;
    case UNDEFINED:
      return htx_futures::protocol::json::Direction::UNDEFINED_INTERNAL;
    case BUY:
      return htx_futures::protocol::json::Direction::BUY;
    case SELL:
      return htx_futures::protocol::json::Direction::SELL;
  }
  return {};
}

static_assert(Helper{roq::Side::UNDEFINED} == htx_futures::protocol::json::Direction{htx_futures::protocol::json::Direction::UNDEFINED_INTERNAL});
static_assert(Helper{roq::Side::BUY} == htx_futures::protocol::json::Direction{htx_futures::protocol::json::Direction::BUY});
static_assert(Helper{roq::Side::SELL} == htx_futures::protocol::json::Direction{htx_futures::protocol::json::Direction::SELL});

template <>
template <>
std::optional<htx_futures::protocol::json::Direction> Map<roq::Side>::helper() const {
  return Helper{args_};
}

// roq::Side ==> htx_futures::protocol::json::Side

template <>
template <>
constexpr Helper<roq::Side>::operator std::optional<htx_futures::protocol::json::Side>() const {
  switch (std::get<0>(args_)) {
    using enum roq::Side;
    case UNDEFINED:
      return htx_futures::protocol::json::Side::UNDEFINED_INTERNAL;
    case BUY:
      return htx_futures::protocol::json::Side::BUY;
    case SELL:
      return htx_futures::protocol::json::Side::SELL;
  }
  return {};
}

static_assert(Helper{roq::Side::UNDEFINED} == htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::UNDEFINED_INTERNAL});
static_assert(Helper{roq::Side::BUY} == htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::BUY});
static_assert(Helper{roq::Side::SELL} == htx_futures::protocol::json::Side{htx_futures::protocol::json::Side::SELL});

template <>
template <>
std::optional<htx_futures::protocol::json::Side> Map<roq::Side>::helper() const {
  return Helper{args_};
}

// roq::TimeInForce ==> htx_futures::protocol::json::TimeInForce

template <>
template <>
constexpr Helper<roq::TimeInForce>::operator std::optional<htx_futures::protocol::json::TimeInForce>() const {
  switch (std::get<0>(args_)) {
    using enum roq::TimeInForce;
    case UNDEFINED:
      return htx_futures::protocol::json::TimeInForce::UNDEFINED_INTERNAL;
    case GFD:
      break;
    case GTC:
      return htx_futures::protocol::json::TimeInForce::GTC;
    case OPG:
      break;
    case IOC:
      return htx_futures::protocol::json::TimeInForce::IOC;
    case FOK:
      return htx_futures::protocol::json::TimeInForce::FOK;
    case GTX:
      break;
    case GTD:
      break;
    case AT_THE_CLOSE:
      break;
    case GOOD_THROUGH_CROSSING:
      break;
    case AT_CROSSING:
      break;
    case GOOD_FOR_TIME:
      break;
    case GFA:
      break;
    case GFM:
      break;
  }
  return {};
}

static_assert(Helper{roq::TimeInForce::UNDEFINED} == htx_futures::protocol::json::TimeInForce{htx_futures::protocol::json::TimeInForce::UNDEFINED_INTERNAL});
static_assert(Helper{roq::TimeInForce::GTC} == htx_futures::protocol::json::TimeInForce{htx_futures::protocol::json::TimeInForce::GTC});
static_assert(Helper{roq::TimeInForce::IOC} == htx_futures::protocol::json::TimeInForce{htx_futures::protocol::json::TimeInForce::IOC});
static_assert(Helper{roq::TimeInForce::FOK} == htx_futures::protocol::json::TimeInForce{htx_futures::protocol::json::TimeInForce::FOK});

template <>
template <>
std::optional<htx_futures::protocol::json::TimeInForce> Map<roq::TimeInForce>::helper() const {
  return Helper{args_};
}

}  // namespace roq
