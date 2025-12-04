#pragma once
#include "SearchSolver.hpp"

class HillClimbing : public SearchSolver {
private:
    bool useRestart;
public:
    HillClimbing(bool restart = false) : useRestart(restart) {}
    bool solve(Grid& grid, bool visualize = true) override;
    std::string getName() const override { return useRestart ? "Hill Climbing (Restart)" : "Hill Climbing (Simple)"; }

private:
    bool runAttempt(Grid& grid, bool visualize, int attempt);
};
