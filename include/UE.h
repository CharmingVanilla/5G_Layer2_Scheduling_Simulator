#pragma once
#include <deque>

struct Position {
    double x;
    double y;
};

struct Velocity {
    double speed;
    double direction; // in degree
};

class UE {
private:
    int id;
    Position position;
    Velocity velocity;

    int actualCqi;
    int reportedCqi;
    std::deque<int> cqiHistory;

    double totalThroughput;
    double averageThroughput;

    int transmissionCount;
    int failedTransmissionCount;

public:

    UE(int id,
       Position position,
       Velocity velocity
    );

    void recordTransmission(double throughput, bool success);
    double calculateBler() const;
    void updateAverageThroughput(double currentThroughput);
    void updatePosition(double deltaTime);




    void updateActualCqi(int newCqi);
    void updateReportedCqi(int delayTTIs);

    int getId() const { return id; };
    int getReportedCqi() const { return reportedCqi; }
    int getActualCqi() const { return actualCqi; }
    Position getPosition() const { return position; }
    double getTotalThroughput() const { return totalThroughput; }
    double getAverageThroughput() const { return averageThroughput; }
    int getTransmissionCount() const { return transmissionCount; }
    int getFailedTransmissionCount() const { return failedTransmissionCount; }
};
