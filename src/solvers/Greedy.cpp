#include "../../include/solvers/Greedy.hpp"
#include <cmath>

bool Greedy::solve(Grid& grid, bool visualize) {
    Node* start = grid.getStart();
    Node* goal = grid.getGoal();

    if (!start || !goal) return false;

    std::priority_queue<Node*, std::vector<Node*>, Node::CompareCost> openSet;
    
    // Reset costs just in case
    for(int y=0; y<grid.getHeight(); ++y) {
        for(int x=0; x<grid.getWidth(); ++x) {
            grid.getNode(x,y)->f = 1e9;
        }
    }

    start->h = distance(start, goal);
    start->f = start->h; // Greedy only cares about h
    openSet.push(start);

    while(!openSet.empty()) {
        Node* current = openSet.top();
        openSet.pop();

        if (current == goal) {
            reconstructPath(current);
            return true;
        }

        if (current->type == NodeType::VISITED) continue;

        if (current != start && current != goal) {
            current->type = NodeType::VISITED;
            if (visualize) grid.print();
        }

        auto neighbors = grid.getNeighbors(current);
        for (Node* neighbor : neighbors) {
            if (neighbor->type == NodeType::VISITED || neighbor->type == NodeType::FRONTIER) continue; 
            // Note: Greedy usually just pushes frontiers. 
            // If it's already in frontier, we might ignore it or update it. 
            // Simplest Greedy: just push if not visited. 
            
            neighbor->parent = current;
            
            // Heuristic
            double h_cost = 0;
            if (grid.is8Connected()) {
                    h_cost = std::sqrt(std::pow(neighbor->x - goal->x, 2) + std::pow(neighbor->y - goal->y, 2));
            } else {
                    h_cost = std::abs(neighbor->x - goal->x) + std::abs(neighbor->y - goal->y);
            }
            
            neighbor->h = h_cost;
            neighbor->f = h_cost; // Greedy f = h
            
            if (neighbor->type != NodeType::GOAL) {
                neighbor->type = NodeType::FRONTIER;
            }
            
            openSet.push(neighbor);
        }
        
        if (visualize) UI::sleep(30);
    }

    return false;
}
