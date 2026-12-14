#include "RoundRobinScheduler.h"
#include "RadioModel.h"
#include "Simulation.h"
#include <vector>
#include <stdexcept>
#include <iostream>

void testSimulationTransmissionCount(){
    RoundRobinScheduler scheduler;
    RadioModel::setSeed(42);

    int totalTransmissionCount=0;
    std::vector<UE> users=runSimulation(100, 10, 0, scheduler);
    for(const UE& user:users){
        totalTransmissionCount += user.getTransmissionCount();
    }

    if(totalTransmissionCount != 100){
        throw std::runtime_error("Total transmission count should be equal to number of TTIs");
    }

}


void testSimulationZero(){
    RoundRobinScheduler scheduler;
    RadioModel::setSeed(42);

    std::vector<UE> users = runSimulation(0,10,0,scheduler);
    if(users.size() != 3){
        throw std::runtime_error("With zero TTIs, there should still be 3 users in the simulation");
    }

    for(const UE& user:users){
        if(user.getTransmissionCount() != 0){
            throw std::runtime_error("With zero TTIs, transmission count should be zero for all users");
        }

        if(user.getFailedTransmissionCount() != 0){
            throw std::runtime_error("With zero TTIs, failed transmission count should be zero for all users");
        }

        if(user.getTotalThroughput() != 0.0){
            throw std::runtime_error("With zero TTIs, total throughput should be zero for all users");
        }

    }

}

void testRRDistribution(){
    RoundRobinScheduler scheduler;
    RadioModel::setSeed(42);

    std::vector<UE> users= runSimulation(100,10,0,scheduler);

    if(users.size() != 3){
        throw std::runtime_error("There should be 3 users in the simulation");
    }
    if(users[0].getTransmissionCount() !=34 ){
        throw std::runtime_error("UE 1 should have 34 transmissions in 100 TTIs with Round Robin scheduling");
    }

    if(users[1].getTransmissionCount() != 33){
        throw std::runtime_error("UE 2 should have 33 transmissions in 100 TTIs with Round Robin scheduling");
    }
    if(users[2].getTransmissionCount() != 33){
        throw std::runtime_error("UE 3 should have 33 transmissions in 100 TTIs with Round Robin scheduling");
    }

}

void testCqiComesFromPosition() {
    RoundRobinScheduler scheduler;
    const std::vector<UE> users = runSimulation(0, 10, 0, scheduler);

    if (!(users[0].getReportedCqi() > users[1].getReportedCqi() &&
          users[1].getReportedCqi() > users[2].getReportedCqi())) {
        throw std::runtime_error(
            "UEs farther from the base station should receive lower CQI"
        );
    }

    if (users[0].getReportedCqi() != users[0].getActualCqi()) {
        throw std::runtime_error("Reported CQI should match the calculated CQI");
    }
}

void testMobilityUpdatesPosition() {
    RoundRobinScheduler scheduler;
    const std::vector<UE> users = runSimulation(1, 10, 0, scheduler);
    const Position firstUserPosition = users[0].getPosition();

    if (firstUserPosition.x <= 100.0 || firstUserPosition.y != 0.0) {
        throw std::runtime_error("UE position should advance according to its velocity");
    }
}

void testSimulationWithCqiDelay() {
    RoundRobinScheduler scheduler;
    const std::vector<UE> users = runSimulation(3, 10, 5, scheduler);
    int totalTransmissionCount = 0;
    for (const UE& user : users) {
        totalTransmissionCount += user.getTransmissionCount();
    }

    if (totalTransmissionCount != 3) {
        throw std::runtime_error(
            "Simulation should schedule every TTI when CQI history is prefilled"
        );
    }
}

void testNegativeCqiDelayIsRejected() {
    RoundRobinScheduler scheduler;
    bool exceptionCaught = false;
    try {
        runSimulation(1, 10, -1, scheduler);
    } catch (const std::invalid_argument&) {
        exceptionCaught = true;
    }

    if (!exceptionCaught) {
        throw std::runtime_error("Negative CQI delay should be rejected");
    }
}


int main() {
    testSimulationTransmissionCount();
    testSimulationZero();
    testRRDistribution();
    testCqiComesFromPosition();
    testMobilityUpdatesPosition();
    testSimulationWithCqiDelay();
    testNegativeCqiDelayIsRejected();
    std::cout << "Simulation transmission count test passed.\n";
    return 0;
}