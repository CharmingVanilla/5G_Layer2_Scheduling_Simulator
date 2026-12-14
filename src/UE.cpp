#include "UE.h"
#include <cmath>
#include <algorithm>
#include <stdexcept>

UE::UE(int id, Position position, Velocity velocity)
    :id(id),
    position(position),
    velocity(velocity),
    actualCqi(0),
    reportedCqi(0),
    totalThroughput(0.0),
    averageThroughput(0.0),
    transmissionCount(0),
    failedTransmissionCount(0){
}

void UE::recordTransmission(double throughput, bool success){

    transmissionCount++;
    if(success){
        totalThroughput += throughput;
    } else {
        failedTransmissionCount++;
    }
}

void UE::updatePosition(double deltaTime) {
    constexpr double pi = 3.14159265358979323846;
    const double angleRad = velocity.direction * pi / 180.0;
    position.x += velocity.speed * std::cos(angleRad) * deltaTime;
    position.y += velocity.speed * std::sin(angleRad) * deltaTime;
}



void UE::updateActualCqi(int newCqi) {
    actualCqi = std::clamp(newCqi, 1, 15); //restrict CQI to be within [1, 15]
    cqiHistory.push_back(actualCqi);
}

void UE::updateReportedCqi(int D) {
    if (D < 0) {
        throw std::invalid_argument("Delay D must be non-negative.");
    }

    const auto delay = static_cast<std::size_t>(D);
    if (cqiHistory.size() <= delay) {
        throw std::logic_error("Not enough CQI history to report with the given delay.");
    } else {
        reportedCqi = cqiHistory.at(cqiHistory.size() - delay - 1);
    }

    while (cqiHistory.size() > delay + 1) {
        cqiHistory.pop_front();
    }
}


double UE::calculateBler() const{
    if(transmissionCount == 0){
        return 0.0;
    }

    return static_cast<double>(failedTransmissionCount)/ transmissionCount;
    //transfer failedTransmission into double
}

void UE::updateAverageThroughput(double currentThroughput){
    const double alpha = 0.1;
    averageThroughput = (1-alpha)*averageThroughput+alpha*currentThroughput;
}