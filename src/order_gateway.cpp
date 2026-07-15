#include "llme/order_gateway.h"
#include "llme/logger.h"

namespace llme {

OrderGateway::OrderGateway(MatchingEngine& engine) : engine_(engine), running_(false) {}

OrderGateway::~OrderGateway() {
    stop();
}

void OrderGateway::start() {
    running_ = true;
}

void OrderGateway::stop() {
    running_ = false;
}

bool OrderGateway::receiveOrder(OrderId id, Side side, Price price, Quantity qty) {
    if (!running_) return false;
    auto order = std::make_shared<Order>(id, side, price, qty);
    if (!Validator::validate(order)) {
        Logger::instance().log("Validation Failed: Order ID " + std::to_string(id));
        return false;
    }
    engine_.submitOrder(std::move(order));
    return true;
}

bool OrderGateway::receiveCancel(OrderId id) {
    if (!running_) return false;
    if (id == 0) return false;
    engine_.submitCancel(id);
    return true;
}

bool OrderGateway::receiveModify(OrderId id, Quantity newQty) {
    if (!running_) return false;
    if (id == 0) return false;
    engine_.submitModify(id, newQty);
    return true;
}

} // namespace llme
