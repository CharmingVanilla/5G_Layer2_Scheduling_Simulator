#pragma once
#include "UE.h"
#include <random>
class RadioModel{
    public: 

    static double cqiToSpectralEfficiency(int cqi);
    static double calculateThroughput(int cqi, int allocateRBs);

    static double getFailureProbability(int cqi);
    static bool isTransmissionSuccessful(int cqi);
    static void setSeed(unsigned int seed);

    static double calculateDistance(
        Position uePosition,
        Position bsPosition
    );

    static double calculatePathLoss(
        double distance
    );

    static double calculaterxPower (double txPowerDbm, double pathlossDbm);
    static double calculateSinr(double rxPowerDbm);

    static int SinrToCqi(double sinrDb);
    static int calculateCqi(
        Position uePosition,
        Position bsPosition,
        double txPowerDbm
    );

    private:
    static std::mt19937 generator;
};
