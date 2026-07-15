#include "llme/matching_engine.h"
#include "llme/order_gateway.h"
#include "llme/logger.h"
#include "llme/statistics.h"
#include <iostream>
#include <chrono>

int main() {
    using namespace llme;

    std::cout << "====================================================\n";
    std::cout << "         Low Latency Matching Engine Demo\n";
    std::cout << "====================================================\n";

    Logger::instance().start();
    MatchingEngine engine;
    engine.start();

    OrderGateway gateway(engine);
    gateway.start();

    // Submit some orders
    gateway.receiveOrder(1, Side::Buy, 100.50, 100);
    gateway.receiveOrder(2, Side::Buy, 100.00, 200);
    gateway.receiveOrder(3, Side::Sell, 100.50, 50);  // partial fill
    gateway.receiveOrder(4, Side::Sell, 100.00, 200); // sweeps

    llme::this_thread::sleep_for(std::chrono::milliseconds(100));

    // Stats
    std::cout << "\n================ STATISTICS ================\n";
    std::cout << "Total Orders Processed: " << Statistics::instance().ordersCount() << "\n";
    std::cout << "Total Trades Generated: " << Statistics::instance().tradesCount() << "\n";
    std::cout << "Average Latency: " << Statistics::instance().averageLatency() << " ns\n";
    std::cout << "Peak Latency: " << Statistics::instance().peakLatency() << " ns\n";
    std::cout << "============================================\n\n";

    gateway.stop();
    engine.stop();
    Logger::instance().stop();

    return 0;
}
