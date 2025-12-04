#pragma once
#include "../Grid.hpp"
#include "../UI.hpp"
#include <vector>
#include <algorithm>

class SearchSolver {
public:
    virtual ~SearchSolver() = default;
    
    // Returns true if path found
    virtual bool solve(Grid& grid, bool visualize = true) = 0;
    virtual std::string getName() const = 0;

protected:
    void reconstructPath(Node* current) {
        Node* temp = current;
        while (temp->parent != nullptr) {
            if (temp->type != NodeType::GOAL) {
                temp->type = NodeType::PATH;
            }
            temp = temp->parent;
        }
    }

    double distance(Node* a, Node* b) {
        // Manhattan distance usually better for 4-connected
        // Euclidean for 8-connected, but we can stick to Euclidean for consistency if needed
        // or check grid connectivity. For now, let's use Euclidean as a general admissible heuristic.
        return std::sqrt(std::pow(a->x - b->x, 2) + std::pow(a->y - b->y, 2));
    }
    
    // Simple delay helper
    void visualStep(Grid& grid) {
        grid.print();
        UI::sleep(50); // Adjust speed here
    }
};
