#pragma once
#include <cmath>
#include <memory>

enum class NodeType {
    EMPTY,
    OBSTACLE,
    START,
    GOAL,
    PATH,
    VISITED,
    FRONTIER, // For visualizing the open set
    ENEMY
};

struct Node {
    int x, y;
    double g = 0.0; // Cost from start
    double h = 0.0; // Heuristic to goal
    double f = 0.0; // Total cost
    
    Node* parent = nullptr;
    NodeType type = NodeType::EMPTY;

    Node(int _x, int _y, NodeType _type = NodeType::EMPTY) 
        : x(_x), y(_y), type(_type) {}

    bool operator==(const Node& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Node& other) const {
        return !(*this == other);
    }
    
    // Helper for priority queues (reverse logic: smallest f is top)
    struct CompareCost {
        bool operator()(const Node* a, const Node* b) {
            return a->f > b->f;
        }
    };
};
