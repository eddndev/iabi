#pragma once
#include "SearchSolver.hpp"

class SimulatedAnnealing : public SearchSolver {
public:
    bool solve(Grid& grid, bool visualize = true) override;
    std::string getName() const override { return "Simulated Annealing"; }
};
