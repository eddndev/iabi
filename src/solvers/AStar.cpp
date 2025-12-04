#include "../../include/solvers/AStar.hpp"
#include <cmath>

bool AStar::solve(Grid& grid, bool visualize) {
    Node* start = grid.getStart();
    Node* goal = grid.getGoal();

    if (!start || !goal) return false;

    std::priority_queue<Node*, std::vector<Node*>, Node::CompareCost> openSet;
    
    start->g = 0;
    start->h = distance(start, goal);
    start->f = start->g + start->h;
    openSet.push(start);

    // To handle the "decrease key" problem simply:
    // We don't track closed set explicitly with a separate list, 
    // we check node->type == VISITED. However, for A*, we might re-visit if we find a shorter path.
    // But with a consistent heuristic, closed set is sufficient.
    // We'll use a 2D array of "best g" implicitly stored in Node::g.
    // We initialized Node::g to 0 in grid reset. But 0 is valid.
    // We need to initialize g to infinity.
    // Let's iterate grid and set g to huge.
    
    for(int y=0; y<grid.getHeight(); ++y) {
        for(int x=0; x<grid.getWidth(); ++x) {
            grid.getNode(x,y)->g = 1e9;
        }
    }
    start->g = 0;

    while(!openSet.empty()) {
        Node* current = openSet.top();
        openSet.pop();

        if (current == goal) {
            reconstructPath(current);
            return true;
        }

        // If we found a shorter way to this node already processed?
        // In consistent heuristic A*, first time we pop is optimal.
        if (current->type == NodeType::VISITED) continue; 

        if (current != start && current != goal) {
            current->type = NodeType::VISITED;
            if (visualize) {
                UI::setCursorPosition(0, 4); // Quick hack to redraw grid efficiently? 
                // Actually calling grid.print() clears and redraws partially or uses cursor.
                // Our grid.print() uses absolute cursor pos.
                grid.print();
                // UI::sleep(10); // Faster
            }
        }

        auto neighbors = grid.getNeighbors(current);
        for (Node* neighbor : neighbors) {
            if (neighbor->type == NodeType::VISITED) continue; // Closed set

            double distCost = (grid.is8Connected()) ? 
                std::sqrt(std::pow(current->x - neighbor->x, 2) + std::pow(current->y - neighbor->y, 2)) : 
                1.0;
            
            double tentative_g = current->g + distCost;

            if (tentative_g < neighbor->g) {
                neighbor->parent = current;
                neighbor->g = tentative_g;
                
                // Heuristic
                double h_cost = 0;
                if (grid.is8Connected()) {
                     h_cost = std::sqrt(std::pow(neighbor->x - goal->x, 2) + std::pow(neighbor->y - goal->y, 2));
                } else {
                     h_cost = std::abs(neighbor->x - goal->x) + std::abs(neighbor->y - goal->y);
                }
                
                neighbor->h = h_cost;
                neighbor->f = neighbor->g + neighbor->h;
                
                if (neighbor->type != NodeType::GOAL) {
                    neighbor->type = NodeType::FRONTIER;
                }
                
                openSet.push(neighbor);
            }
        }
        
        if (visualize) UI::sleep(20);
    }

    return false;
}
