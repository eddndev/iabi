#pragma once
#include "SearchSolver.hpp"
#include <queue>

class Greedy : public SearchSolver {
public:
    bool solve(Grid& grid, bool visualize = true) override;
    std::string getName() const override { return "Greedy Best-First Search"; }
};
