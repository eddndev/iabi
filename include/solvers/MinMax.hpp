#pragma once
#include "SearchSolver.hpp"

class MinMax : public SearchSolver {
public:
    bool solve(Grid& grid, bool visualize = true) override;
    std::string getName() const override { return "MinMax Alpha-Beta (Agent vs Enemy)"; }

private:
    int minimax(Grid& grid, Node* agent, Node* enemy, int depth, bool isMaximizing, int alpha, int beta);
    int evaluate(Node* agent, Node* enemy, Node* goal);
};
