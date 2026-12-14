#include <iostream>
#include <vector>

#include "UE.h"
#include "RadioModel.h"
#include "RoundRobinScheduler.h"
#include "ProportionalFairScheduler.h"
#include <stdexcept>

UE makeUE(int id, int cqi) {
    UE user(id, Position{0.0, 0.0}, Velocity{0.0, 0.0});
    user.updateActualCqi(cqi);
    user.updateReportedCqi(0);
    return user;
}

void testCqiRange() {
    for (double distance = 1.0; distance <= 100000.0; distance *= 2.0) {
        const int cqi = RadioModel::calculateCqi(
            Position{distance, 0.0},
            Position{0.0, 0.0},
            30.0
        );
        if (cqi < 1 || cqi > 15) {
            throw std::runtime_error("CQI should always be in the range [1, 15]");
        }
    }

    std::cout << "CQI range test passed.\n";
}

//RoundRobin Tests
void testRoundRobinOrder() {

    std::vector<UE> users;

    users.push_back(makeUE(1, 10));
    users.push_back(makeUE(2, 10));
    users.push_back(makeUE(3, 10));

    RoundRobinScheduler scheduler{};

    if(scheduler.selectUE(users).getId() != 1){
        throw std::runtime_error("First selected UE should be UE 1");
    }

    if(scheduler.selectUE(users).getId() != 2){
        throw std::runtime_error("Second selected UE should be UE 2");
    }

    if(scheduler.selectUE(users).getId() != 3){
        throw std::runtime_error("Third selected UE should be UE 3");
    }

    if(scheduler.selectUE(users).getId() != 1){
        throw std::runtime_error("Fourth selected UE should be UE 1");
    }

    std::cout << "Round-robin order test passed.\n";

}

void testRoundRobinEmptyList(){

    std::vector<UE> users;
    RoundRobinScheduler scheduler{};

    bool exceptionCaught = false;

    try{
        scheduler.selectUE(users);

    }catch(const std::runtime_error& error){
        exceptionCaught = true; //Confirm the expected exception was thrown
    }

    if(exceptionCaught == false){
        throw std::runtime_error("Selecting from an empty list should throw an exception");
    }
}

void testRoundRobinSingleUser(){
    std::vector<UE> users;
    users.push_back(makeUE(7, 10));

    RoundRobinScheduler scheduler{};
    for(int i=0; i<5 ;i++){
        if(scheduler.selectUE(users).getId() != 7){
            throw std::runtime_error("With a single user, the selected UE should always be UE 7");
        }
    }

}

// Proportional Fair Tests

void testPFselection(){
    // same avergae throughput, different CQI
    std::vector<UE> users;
    users.push_back(makeUE(1, 5));
    users.push_back(makeUE(2, 15));

    users[0].updateAverageThroughput(1000.0);
    users[1].updateAverageThroughput(1000.0);

    ProportionalFairScheduler scheduler{};
    if(scheduler.selectUE(users).getId() != 2){
        throw std::runtime_error("With same average throughput, the UE with higher CQI should be selected");
    }
}

void testPFUsesHistory(){
    //same cqi different average throughput
    std::vector<UE> users;
    users.push_back(makeUE(1, 10));
    users.push_back(makeUE(2, 10));

    users[0].updateAverageThroughput(1000.0);
    users[1].updateAverageThroughput(2000.0);

    ProportionalFairScheduler scheduler{};
    if(scheduler.selectUE(users).getId() != 1){
        throw std::runtime_error("With same CQI, the UE with lower average throughput should be selected");
    }

}

void testRFWithZeroHistory(){
    std::vector<UE> users;
    users.push_back(makeUE(1, 5));
    users.push_back(makeUE(2, 15));

    ProportionalFairScheduler scheduler{};
    if(scheduler.selectUE(users).getId() != 2){
        throw std::runtime_error("With zero average throughput, the UE with higher CQI should be selected");
    }

}

void testPFTieBreaking(){
    std::vector<UE> users;
    users.push_back(makeUE(1, 10));
    users.push_back(makeUE(2, 10));

    users[0].updateAverageThroughput(1000.0);
    users[1].updateAverageThroughput(1000.0);

    ProportionalFairScheduler scheduler{};
    if(scheduler.selectUE(users).getId()!=1){
        throw std::runtime_error("With same CQI and same average throughput, the first UE should be selected");
    }

}

void testPFEmptyList(){
    std::vector<UE> users;
    ProportionalFairScheduler scheduler{};

    bool exceptionCaught = false;

    try{
        scheduler.selectUE(users);

    }catch(const std::runtime_error& error){
        exceptionCaught = true; //Confirm the expected exception was thrown
    }

    if(exceptionCaught == false){
        throw std::runtime_error("Selecting from an empty list should throw an exception");
    }
}

void testSchedulerPolymorphism(){
    std::vector<UE> users;
    users.push_back(makeUE(1, 5));
    users.push_back(makeUE(2, 15));

    RoundRobinScheduler rr{};
    Scheduler& scheduler= rr; // Polymorphic behavior
    if(scheduler.selectUE(users).getId() != 1){
        throw std::runtime_error("Polymorphic call to RoundRobinScheduler failed");
    }

    ProportionalFairScheduler pf{};
    Scheduler& scheduler2= pf; // Polymorphic behavior
    if(scheduler2.selectUE(users).getId() != 2){
        throw std::runtime_error("Polymorphic call to ProportionalFairScheduler failed");
    }
}



int main() {
    testRoundRobinOrder();
    testRoundRobinEmptyList();
    testRoundRobinSingleUser();
    testCqiRange();
    testPFselection();
    testPFUsesHistory();
    testRFWithZeroHistory();
    testPFTieBreaking();
    testPFEmptyList();
    testSchedulerPolymorphism();
    std::cout << "\nAll tests passed!\n";

    return 0;
}