//UE: initialization, statistics and average throughput calculation
#include "UE.h"
#include <stdexcept>
#include <iostream>
#include <cmath>

void testUEInitialState(){
    UE user(1, Position{1.0, 2.0}, Velocity{3.0, 90.0});

    if(user.getId() != 1){
        throw std::runtime_error("Incorrect UE ID");
    }

    user.updateActualCqi(10);
    user.updateReportedCqi(0);
    if(user.getReportedCqi() != 10){
        throw std::runtime_error("Incorrect UE CQI");
    }

    if(user.getTotalThroughput() != 0.0){
        throw std::runtime_error("new UE should have 0.0 throughput");
    }

    if(user.getTransmissionCount() != 0){
        throw std::runtime_error("new UE should have 0 transmission count");
    }
}

void testSuccessfulTransmission(){
    UE user(1, Position{0.0, 0.0}, Velocity{0.0, 0.0});
    user.recordTransmission(1000.0, true);
    if(user.getTotalThroughput() != 1000.0){
        throw std::runtime_error("Total throughput should be 1000.0 after one successful transmission");
    }

    if(user.getTransmissionCount() != 1){
        throw std::runtime_error("Transmission count should be 1 after one successful transmission");
    }

    if(user.getFailedTransmissionCount() != 0){
        throw std::runtime_error("Failed transmission count should be 0 after one successful transmission");
    }
}

void testFailedTransmission(){
    UE user(1, Position{0.0, 0.0}, Velocity{0.0, 0.0});
    user.recordTransmission(1000.0, false);
    if(user.getTotalThroughput() != 0.0){
        throw std::runtime_error("Total throughput should be 0.0 after one failed transmission");
    }

    if(user.getTransmissionCount() != 1){
        throw std::runtime_error("Transmission count should be 1 after one failed transmission");
    }

    if(user.getFailedTransmissionCount() != 1){
        throw std::runtime_error("Failed transmission count should be 1 after one failed transmission");
    }
}

void testBlerCalculation(){
    UE user(1, Position{0.0, 0.0}, Velocity{0.0, 0.0});
    user.recordTransmission(1000.0, true);
    user.recordTransmission(500.0, true);
    user.recordTransmission(800.0, false);
    user.recordTransmission(200.0, false);

    if(user.getTotalThroughput() != 1500.0){
        throw std::runtime_error("Total throughput should be 1500.0 after two successful transmissions");
    }

    if(user.getTransmissionCount() !=4 ){
        throw std::runtime_error("Transmission count should be 4 after four transmissions");
    }

    if(user.getFailedTransmissionCount() != 2){
        throw std::runtime_error("Failed transmission count should be 2 after two failed transmissions");
    }

    if(user.calculateBler() != 0.5){
        throw std::runtime_error("BLER should be 0.5 after two failed transmissions out of four");
    }

}

void testBlerWithoutTransmission(){
    UE user(1, Position{0.0, 0.0}, Velocity{0.0, 0.0});

    if(user.calculateBler() != 0.0){
        throw std::runtime_error("BLER should be 0.0 when there are no transmissions");
    }

}

void testAverageThroughput(){
    UE user(1, Position{0.0, 0.0}, Velocity{0.0, 0.0});
    user.updateAverageThroughput(100.0);

    double expectedAverage_0 = 10.0;
    if(!std::isfinite(user.getAverageThroughput()) || std::abs(user.getAverageThroughput() - expectedAverage_0) > 1e-9){
        throw std::runtime_error("Average throughput calculation is incorrect");
    }

    user.updateAverageThroughput(100.0);
    double expectedAverage_1 = 19.0;
    if(!std::isfinite(user.getAverageThroughput()) || std::abs(user.getAverageThroughput() - expectedAverage_1) > 1e-9){
        throw std::runtime_error("Average throughput calculation is incorrect");
    }


    user.updateAverageThroughput(0.0);
    double expectedAverage_2 = 17.1;
    if(!std::isfinite(user.getAverageThroughput()) || std::abs(user.getAverageThroughput() - expectedAverage_2) > 1e-9){
        throw std::runtime_error("Average throughput calculation is incorrect");
    }

}

void testMobilityAndCqi() {
    UE user(1, Position{1.0, 2.0}, Velocity{2.0, 90.0});
    user.updatePosition(0.5);
    const Position position = user.getPosition();
    if (std::abs(position.x - 1.0) > 1e-9 ||
        std::abs(position.y - 3.0) > 1e-9) {
        throw std::runtime_error("UE position update is incorrect");
    }

    user.updateActualCqi(20);
    user.updateReportedCqi(0);
    if (user.getReportedCqi() != 15 || user.getActualCqi() != 15) {
        throw std::runtime_error("CQI should be clamped to the range [1, 15]");
    }
}

int main(){

    testUEInitialState();
    std::cout << "UE initialization test passed.\n";
    testSuccessfulTransmission();
    std::cout << "UE successful transmission test passed.\n";
    testFailedTransmission();
    std::cout << "UE failed transmission test passed.\n";
    testBlerCalculation();
    std::cout << "UE BLER calculation test passed.\n";
    testBlerWithoutTransmission();
    std::cout << "UE BLER without transmission test passed.\n";
    testAverageThroughput();
    std::cout << "UE average throughput test passed.\n";
    testMobilityAndCqi();
    std::cout << "UE mobility and CQI test passed.\n";
    return 0;
}