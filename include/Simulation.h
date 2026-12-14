#pragma once
#include "UE.h"
#include "scheduler.h"
#include <vector>

std::vector<UE> runSimulation(
    int numberOfTTIs,
    int allocatedRBs,
    int D, // delay in TTIs
    Scheduler& scheduler
);