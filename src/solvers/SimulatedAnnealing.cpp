#include "../../include/solvers/SimulatedAnnealing.hpp"
#include <cmath>
#include <random>
#include <algorithm>

bool SimulatedAnnealing::solve(Grid& grid, bool visualize) {
    Node* current = grid.getStart();
    Node* goal = grid.getGoal();
    
    if (!current || !goal) return false;

    double T = 100.0;
    double coolingRate = 0.95;
    int maxSteps = 2000;
    
    std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    auto getH = [&](Node* n) {
         return grid.is8Connected() ? 
            std::sqrt(std::pow(n->x - goal->x, 2) + std::pow(n->y - goal->y, 2)) : 
            std::abs(n->x - goal->x) + std::abs(n->y - goal->y);
    };

    for (int step = 0; step < maxSteps; ++step) {
        if (current == goal) {
            reconstructPath(current);
            return true;
        }

        if (visualize) {
            // Clear previous position marker if needed, or just mark path
            // SA "wanders", so showing all visited might be messy.
            // Let's show current head.
            grid.print();
            std::cout << "Temp: " << T << " Step: " << step << "\n";
            UI::sleep(20);
        }

        auto neighbors = grid.getNeighbors(current);
        if (neighbors.empty()) break;

        // Pick a random neighbor
        std::uniform_int_distribution<> indexDis(0, neighbors.size() - 1);
        Node* next = neighbors[indexDis(gen)];

        // Calculate Energy (Heuristic)
        double currentE = getH(current);
        double nextE = getH(next);
        double delta = nextE - currentE;

        bool accept = false;
        if (delta < 0) {
            accept = true; // Better
        } else {
            // Worse, accept with probability
            double p = std::exp(-delta / T);
            if (dis(gen) < p) {
                accept = true;
            }
        }

        if (accept) {
            next->parent = current;
            // Visual trail
            if (current->type != NodeType::START) current->type = NodeType::VISITED;
            current = next;
            if (current->type != NodeType::GOAL) current->type = NodeType::PATH; // Head
        }

        T *= coolingRate;
        if (T < 0.001) T = 0.001; // Freeze
    }

    return false;
}
