#include "Grid.hpp"
#include "UI.hpp"
#include <iostream>

Grid::Grid(int w, int h) : width(w), height(h), startNode(nullptr), goalNode(nullptr), use8Connected(false) {
    grid.resize(height);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            grid[y].emplace_back(x, y, NodeType::EMPTY);
        }
    }
}

void Grid::setConnectivity(bool eightConnected) {
    use8Connected = eightConnected;
}

bool Grid::is8Connected() const {
    return use8Connected;
}

Node* Grid::getNode(int x, int y) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        return &grid[y][x];
    }
    return nullptr;
}

void Grid::setStart(int x, int y) {
    if (startNode) startNode->type = NodeType::EMPTY;
    startNode = getNode(x, y);
    if (startNode) startNode->type = NodeType::START;
}

void Grid::setGoal(int x, int y) {
    if (goalNode) goalNode->type = NodeType::EMPTY;
    goalNode = getNode(x, y);
    if (goalNode) goalNode->type = NodeType::GOAL;
}

void Grid::resetGrid() {
    for (auto& row : grid) {
        for (auto& node : row) {
            if (node.type == NodeType::VISITED || node.type == NodeType::PATH || node.type == NodeType::FRONTIER) {
                node.type = NodeType::EMPTY;
            }
            node.g = 0;
            node.h = 0;
            node.f = 0;
            node.parent = nullptr;
        }
    }
    // Ensure Start and Goal are preserved
    if (startNode) startNode->type = NodeType::START;
    if (goalNode) goalNode->type = NodeType::GOAL;
}

std::vector<Node*> Grid::getNeighbors(Node* node) {
    std::vector<Node*> neighbors;
    int directions[8][2] = {
        {0, -1}, {0, 1}, {-1, 0}, {1, 0}, // 4-connected
        {-1, -1}, {1, -1}, {-1, 1}, {1, 1} // Diagonals
    };

    int limit = use8Connected ? 8 : 4;

    for (int i = 0; i < limit; ++i) {
        int nx = node->x + directions[i][0];
        int ny = node->y + directions[i][1];

        Node* neighbor = getNode(nx, ny);
        if (neighbor && neighbor->type != NodeType::OBSTACLE) {
            neighbors.push_back(neighbor);
        }
    }
    return neighbors;
}

void Grid::initializeDefaultMap() {
    // Create a U-shape obstacle to trap greedy/hill-climbing
    for (int y = 2; y < 8; ++y) {
        getNode(5, y)->type = NodeType::OBSTACLE;
    }
    for (int y = 2; y < 8; ++y) {
        getNode(9, y)->type = NodeType::OBSTACLE;
    }
    for (int x = 5; x <= 9; ++x) {
        getNode(x, 7)->type = NodeType::OBSTACLE;
    }

    // Some random scattered walls
    getNode(2, 2)->type = NodeType::OBSTACLE;
    getNode(3, 2)->type = NodeType::OBSTACLE;
    getNode(12, 5)->type = NodeType::OBSTACLE;
    getNode(12, 6)->type = NodeType::OBSTACLE;
    
    setStart(7, 5); // Inside the U-shape (trap)
    setGoal(12, 2);
}

void Grid::print() {
    UI::setCursorPosition(0, 4); // Keep header visible
    std::cout << "  ";
    for (int x = 0; x < width; ++x) std::cout << "__";
    std::cout << "\n";

    for (int y = 0; y < height; ++y) {
        std::cout << " |";
        for (int x = 0; x < width; ++x) {
            Node& n = grid[y][x];
            std::string symbol = "  ";
            
            switch (n.type) {
                case NodeType::EMPTY:    std::cout << UI::BLACK << "." << UI::RESET << " "; break;
                case NodeType::OBSTACLE: std::cout << UI::BG_WHITE << "  " << UI::RESET; break;
                case NodeType::START:    std::cout << UI::BG_BLUE << "S " << UI::RESET; break;
                case NodeType::GOAL:     std::cout << UI::BG_GREEN << "G " << UI::RESET; break;
                case NodeType::PATH:     std::cout << UI::BG_YELLOW << "  " << UI::RESET; break;
                case NodeType::VISITED:  std::cout << UI::MAGENTA << "." << UI::RESET << " "; break;
                case NodeType::FRONTIER: std::cout << UI::CYAN << "+" << UI::RESET << " "; break;
                case NodeType::ENEMY:    std::cout << UI::BG_RED << "E " << UI::RESET; break;
            }
        }
        std::cout << "|\n";
    }
    std::cout << "  ";
    for (int x = 0; x < width; ++x) std::cout << "--";
    std::cout << "\n";
}
