#include <iostream>
#include <vector>
#include "UE.h"
#include "RoundRobinScheduler.h"
#include "RadioModel.h"
#include "ProportionalFairScheduler.h"
#include <string>
#include "Simulation.h"


double calculateJainFairness(const std::vector<UE>& users) {
    double sum = 0.0;
    double squareSum = 0.0;

    for (const UE& user : users) {
        sum += user.getTotalThroughput();
        squareSum += user.getTotalThroughput() * user.getTotalThroughput();
    }

    if (squareSum == 0.0) {
        return 0.0;
    }

    return (sum * sum) /
           (users.size() * squareSum);
} //closer to 1 more fair


void printResults(
    const std::string& schedulerName,
    const std::vector<UE>& users
) {
    double totalSystemThroughput = 0.0;
    int totalTransmissions = 0;
    int totalFailures = 0;

    std::cout
        << "\n===== "
        << schedulerName
        << " Results =====\n";

    for (const UE& user : users) {
        totalSystemThroughput += user.getTotalThroughput();
        totalTransmissions += user.getTransmissionCount();
        totalFailures += user.getFailedTransmissionCount();

        std::cout
            << "UE " << user.getId()
            << " | CQI: " << user.getReportedCqi()
            << " | Scheduling Count: "
            << user.getTransmissionCount()
            << " | Throughput: "
            << user.getTotalThroughput()
            << " | BLER: "
            << user.calculateBler() * 100.0
            << "%\n";
    }

    double averageBler = 0.0;

    if (totalTransmissions > 0) {
        averageBler =
            static_cast<double>(totalFailures)
            / totalTransmissions;
    }

    std::cout
        << "Total System Throughput: "
        << totalSystemThroughput
        << "\nAverage BLER: "
        << averageBler * 100.0
        << "%"
        << "\nJain Fairness Index: "
        << calculateJainFairness(users)
        << "\n";
}



*/ 



int main() {
    const int numberOfTTIs = 1000;
    const int allocatedRBs = 10;
    const int cqiDelayTTIs = 2;

    RoundRobinScheduler rr;
    ProportionalFairScheduler pf;
    RadioModel::setSeed(42);
    std::vector<UE> roundRobinUsers =
        runSimulation(
            numberOfTTIs,
            allocatedRBs,
            cqiDelayTTIs,
            rr
        );

    RadioModel::setSeed(42); //make sure same input
    std::vector<UE> proportionalFairUsers =
        runSimulation(
            numberOfTTIs,
            allocatedRBs,
            cqiDelayTTIs,
            pf

        );

    printResults(
        "Round Robin",
        roundRobinUsers
    );

    printResults(
        "Proportional Fair",
        proportionalFairUsers
    );

    return 0;
}