#include "RadioModel.h"
#include <random>
#include <cmath>
#include <algorithm>

std::mt19937 RadioModel::generator(42);

void RadioModel::setSeed(unsigned int seed) {
    generator.seed(seed);
}// decide the start state


double RadioModel::cqiToSpectralEfficiency(int cqi){
    static const double efficiencyTable[16]={ //static 表具有整个程序运行期间的生命周期
        0.0,
        0.1523,
        0.2344,
        0.3770,
        0.6016,
        0.8770,
        1.1758,
        1.4766,
        1.9141,
        2.4063,
        2.7305,
        3.3223,
        3.9023,
        4.5234,
        5.1152,
        5.5547
    };

    if (cqi<1){
        cqi=1;
    }

    if(cqi>15){
        cqi=15;
    }

    return efficiencyTable[cqi];
}

double RadioModel::calculateThroughput(int cqi, int allocateRBs){
    double spectralEfficiency=cqiToSpectralEfficiency(cqi);
    return allocateRBs*spectralEfficiency*180.0; //simplify model
}

double RadioModel::getFailureProbability(int cqi) {
    if (cqi <= 3) {
        return 0.35;
    }

    if (cqi <= 6) {
        return 0.20;
    }

    if (cqi <= 9) {
        return 0.10;
    }

    if (cqi <= 12) {
        return 0.05;
    }

    return 0.02;
}

bool RadioModel::isTransmissionSuccessful(int cqi) {
    double failureProbability =
        getFailureProbability(cqi);

   /*static std::random_device randomDevice; //随机数种子
    static std::mt19937 generator(randomDevice()); //随机生成器 */

    std::uniform_real_distribution<double> distribution(
        0.0,
        1.0
    );

    double randomValue = distribution(generator);

    return randomValue >= failureProbability;
}

double RadioModel::calculateDistance(
        Position uePosition,
        Position bsPosition
    ){
        double distance = std::sqrt(
            std::pow(uePosition.x - bsPosition.x, 2) +
            std::pow(uePosition.y - bsPosition.y, 2)
        );
        return distance;
    }

//PL（d）=PL（d0）+10nlog10（d/d0）
//d0 can not be 0
double RadioModel::calculatePathLoss(
        double distance
    ){
        //we assume frequency=3.5GHZ
        constexpr double frequencyGhz=3.5;
        constexpr double pathLossExponent=3.0;
        constexpr double referenceDistance=1.0; // in meters

        distance=std::max(distance, referenceDistance); // ensure distance is at least 1 meter

        double pathLossAt1m= 32.4+20.0* std::log10(frequencyGhz);
        double pathLoss=pathLossAt1m+10.0*pathLossExponent*std::log10(distance/referenceDistance);

        return pathLoss; //db

    }

double RadioModel::calculaterxPower(double txPowerDbm, double pathlossDbm){

    double rxPowerDbm=txPowerDbm-pathlossDbm;
    return rxPowerDbm;
}

//Ndbm=-174=log10（B）+NF
double RadioModel::calculateSinr(double rxPowerDbm){

    constexpr double noiseFigureDb=9.0; // typical value for UE
    constexpr double bandwidthHz=180000.0; // 180 kHz for one RB

    double noisePowerDbm=-174.0+10.0*std::log10(bandwidthHz)+noiseFigureDb;

    double sinrDb=rxPowerDbm-noisePowerDbm;

    return sinrDb;

}

int RadioModel::SinrToCqi(double sinrDb){

    if (sinrDb < -6.0) return 1;
    if (sinrDb < -4.0) return 2;
    if (sinrDb < -2.0) return 3;
    if (sinrDb <  0.0) return 4;
    if (sinrDb <  2.0) return 5;
    if (sinrDb <  4.0) return 6;
    if (sinrDb <  6.0) return 7;
    if (sinrDb <  8.0) return 8;
    if (sinrDb < 10.0) return 9;
    if (sinrDb < 12.0) return 10;
    if (sinrDb < 14.0) return 11;
    if (sinrDb < 16.0) return 12;
    if (sinrDb < 18.0) return 13;
    if (sinrDb < 20.0) return 14;

    return 15;

}

int RadioModel::calculateCqi(
    Position uePosition,
    Position bsPosition,
    double txPowerDbm
) {
    const double distance = calculateDistance(uePosition, bsPosition);
    const double pathLossDb = calculatePathLoss(distance);
    const double rxPowerDbm = calculaterxPower(txPowerDbm, pathLossDb);
    const double sinrDb = calculateSinr(rxPowerDbm);
    return SinrToCqi(sinrDb);
}