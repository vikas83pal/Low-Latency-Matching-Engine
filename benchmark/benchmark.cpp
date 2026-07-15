#include "llme/matching_engine.h"
#include "llme/order_gateway.h"
#include "llme/logger.h"
#include "llme/statistics.h"
#include <iostream>
#include <chrono>
#include <random>
#include <iomanip>
#include <vector>

void runBenchmark(size_t totalOrders) {
    using namespace llme;
    Logger::instance().setEnabled(false);
    Statistics::instance().reset();

    MatchingEngine engine;
    engine.start();

    OrderGateway gateway(engine);
    gateway.start();

    std::mt19937 rng(1337);
    std::uniform_real_distribution<double> priceDist(90.0, 110.0);
    std::uniform_int_distribution<uint64_t> qtyDist(1, 1000);
    std::uniform_int_distribution<int> sideDist(0, 1);

    auto start = std::chrono::high_resolution_clock::now();

    for (size_t i = 1; i <= totalOrders; ++i) {
        Side side = (sideDist(rng) == 0) ? Side::Buy : Side::Sell;
        double price = std::round(priceDist(rng) * 100.0) / 100.0;
        Quantity qty = qtyDist(rng);
        gateway.receiveOrder(i, side, price, qty);
    }

    // Wait until matching engine queue is empty
    while (engine.queue().size() > 0) {
        this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    this_thread::sleep_for(std::chrono::milliseconds(50));

    auto end = std::chrono::high_resolution_clock::now();
    double totalSeconds = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() / 1000000.0;

    double ordersPerSec = totalOrders / totalSeconds;
    double avgLatencyNs = Statistics::instance().averageLatency();
    double peakLatencyNs = Statistics::instance().peakLatency();

    std::cout << "| " << std::setw(15) << totalOrders
              << " | " << std::setw(15) << std::fixed << std::setprecision(4) << totalSeconds
              << " | " << std::setw(15) << std::fixed << std::setprecision(0) << ordersPerSec
              << " | " << std::setw(18) << std::fixed << std::setprecision(1) << avgLatencyNs
              << " | " << std::setw(18) << std::fixed << std::setprecision(1) << peakLatencyNs
              << " |" << std::endl;

    gateway.stop();
    engine.stop();
}

int main() {
    std::cout << "=========================================================================================\n";
    std::cout << "                                  BENCHMARK REPORT                                      \n";
    std::cout << "=========================================================================================\n";
    std::cout << "| " << std::setw(15) << "Total Orders"
              << " | " << std::setw(15) << "Duration (s)"
              << " | " << std::setw(15) << "Orders / Sec"
              << " | " << std::setw(18) << "Avg Latency (ns)"
              << " | " << std::setw(18) << "Peak Latency (ns)"
              << " |" << std::endl;
    std::cout << "|-----------------|-----------------|-----------------|--------------------|--------------------|\n";

    runBenchmark(10000);
    runBenchmark(100000);
    runBenchmark(1000000);

    std::cout << "=========================================================================================\n";
    return 0;
}
