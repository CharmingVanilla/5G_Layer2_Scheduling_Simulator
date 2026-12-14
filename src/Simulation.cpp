#include "Simulation.h"
#include "RadioModel.h"
#include <stdexcept>

namespace {
constexpr Position baseStationPosition{0.0, 0.0};
constexpr double baseStationTransmitPowerDbm = 30.0;
constexpr double ttiDurationSeconds = 0.001;
}

std::vector<UE> runSimulation(
    int numberOfTTIs,
    int allocatedRBs,
    int D,
    Scheduler& scheduler
){
    if (D < 0) {
        throw std::invalid_argument("CQI delay must be non-negative.");
    }

    std::vector<UE> users;
    users.emplace_back(1, Position{100.0, 0.0}, Velocity{1.0, 0.0});
    users.emplace_back(2, Position{500.0, 0.0}, Velocity{3.0, 0.0});
    users.emplace_back(3, Position{1000.0, 0.0}, Velocity{5.0, 0.0});

    for (UE& user : users) {
        const int initialCqi = RadioModel::calculateCqi(
            user.getPosition(),
            baseStationPosition,
            baseStationTransmitPowerDbm
        );
        user.updateActualCqi(initialCqi);

        // Hold the initial CQI during startup until delayed reports are available.
        for (int sample = 0; sample < D; ++sample) {
            user.updateActualCqi(initialCqi);
        }
        user.updateReportedCqi(D);
    }

    for (int tti = 0; tti < numberOfTTIs; ++tti) {
        for (UE& user : users) {
            user.updatePosition(ttiDurationSeconds);
            user.updateActualCqi(RadioModel::calculateCqi(
                user.getPosition(),
                baseStationPosition,
                baseStationTransmitPowerDbm
            ));
            user.updateReportedCqi(D);
        }

        UE& selectedUE =
            scheduler.selectUE(users);

        double estimatedThroughput =
            RadioModel::calculateThroughput(
                selectedUE.getReportedCqi(),
                allocatedRBs
            );

        bool success =
            RadioModel::isTransmissionSuccessful(
                selectedUE.getActualCqi()
            );

        double deliveredThroughput =
            success ? estimatedThroughput : 0.0;

        for (UE& user : users) {
            if (user.getId() == selectedUE.getId()) {
                user.updateAverageThroughput(
                    deliveredThroughput
                );
            } else {
                user.updateAverageThroughput(0.0);
            }
        }

        selectedUE.recordTransmission(
            deliveredThroughput,
            success
        );
    }

    return users;
}