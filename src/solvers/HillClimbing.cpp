#include "../../include/solvers/HillClimbing.hpp"
#include <cmath>
#include <random>
#include <algorithm>

bool HillClimbing::solve(Grid& grid, bool visualize) {
    int maxRestarts = useRestart ? 10 : 0;
    
    for (int i = 0; i <= maxRestarts; ++i) {
        if (visualize && i > 0) {
            UI::drawHeader("Restarting... Attempt " + std::to_string(i + 1));
            UI::sleep(500);
        }
        
        // Reset grid for new attempt (clears visited/parents)
        grid.resetGrid();
        
        if (runAttempt(grid, visualize, i)) {
            return true;
        }
    }
    return false;
}

bool HillClimbing::runAttempt(Grid& grid, bool visualize, int attempt) {
    Node* current = grid.getStart();
    Node* goal = grid.getGoal();
    
    if (!current || !goal) return false;
    
    // Random engine for noise if restarting
    std::mt19937 gen(123 + attempt); // Fixed seed per attempt for reproducibility/demo
    std::uniform_real_distribution<> dis(0.0, 2.0 * attempt); // More noise on later attempts

    // Heuristic function with noise
    auto getH = [&](Node* n) {
        double baseH = grid.is8Connected() ? 
            std::sqrt(std::pow(n->x - goal->x, 2) + std::pow(n->y - goal->y, 2)) : 
            std::abs(n->x - goal->x) + std::abs(n->y - goal->y);
        
        // Add noise only if we are in restart mode (attempt > 0)
        if (attempt > 0) {
             return baseH + dis(gen);
        }
        return baseH;
    };

    current->h = getH(current);
    
    while (current != goal) {
        if (current != grid.getStart()) {
            current->type = NodeType::PATH; // Mark trail as we go (it's a single path)
            if (visualize) {
                grid.print();
                UI::sleep(100);
            }
        }

        auto neighbors = grid.getNeighbors(current);
        if (neighbors.empty()) return false;

        Node* bestNeighbor = nullptr;
        double bestH = 1e9;
        
        // Find best neighbor (Steepest Ascent)
        for (Node* neighbor : neighbors) {
            // Avoid cycles: don't go back to parent
            // But HC usually doesn't store parent logic like A*. 
            // We check if neighbor == current->parent to prevent immediate flip-flop.
            if (current->parent && neighbor == current->parent) continue;

            // Also avoid visited to prevent loops
            if (neighbor->type == NodeType::PATH || neighbor->type == NodeType::VISITED) continue;

            double h = getH(neighbor);
            
            if (h < bestH) {
                bestH = h;
                bestNeighbor = neighbor;
            }
        }

        // Standard HC: Only move if improvement (or equal for plateaus, but risky)
        // Here: If best neighbor is worse than current, we are stuck (Local Opt).
        // BUT for Pathfinding, "Current H" is distance to goal. 
        // If we are getting closer, H decreases.
        // If bestH >= current->h, we are not getting closer? 
        // Actually, in obstacle avoidance, sometimes we must go away (increase H) to go around.
        // Pure HC *refuses* to go up cost. It stops.
        
        double currentH = getH(current);
        
        // Allow equal to move on plateaus, but strict improvement is safer to define "stuck"
        if (!bestNeighbor || bestH >= currentH) {
            // Stuck!
            if (visualize) {
                std::cout << UI::RED << "Stuck at local optimum!" << UI::RESET << std::endl;
                UI::sleep(1000);
            }
            return false;
        }

        bestNeighbor->parent = current;
        current = bestNeighbor;
    }

    // Reached goal
    reconstructPath(current);
    return true;
}
