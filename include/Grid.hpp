#pragma once
#include <vector>
#include <string>
#include "Node.hpp"

class Grid {
private:
    int width;
    int height;
    std::vector<std::vector<Node>> grid;
    Node* startNode;
    Node* goalNode;
    bool use8Connected;

public:
    Grid(int w, int h);
    
    void initializeDefaultMap();
    void resetGrid(); // Clears path/visited, keeps obstacles/start/goal
    
    void setConnectivity(bool eightConnected);
    bool is8Connected() const;

    int getWidth() const { return width; }
    int getHeight() const { return height; }

    Node* getNode(int x, int y);
    std::vector<Node*> getNeighbors(Node* node);
    
    void setStart(int x, int y);
    void setGoal(int x, int y);
    Node* getStart() { return startNode; }
    Node* getGoal() { return goalNode; }

    void print();
};
