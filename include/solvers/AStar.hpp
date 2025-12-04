#pragma once
#include "SearchSolver.hpp"
#include <queue>
#include <unordered_map>

class AStar : public SearchSolver {
public:
    bool solve(Grid& grid, bool visualize = true) override;
    std::string getName() const override { return "A* Search"; }
};
