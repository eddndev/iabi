#include "../../include/solvers/MinMax.hpp"
#include <algorithm>
#include <limits>

bool MinMax::solve(Grid& grid, bool visualize) {
    Node* agent = grid.getStart();
    Node* goal = grid.getGoal();
    
    // Spawn Enemy
    Node* enemy = grid.getNode(grid.getWidth() - 2, grid.getHeight() - 2);
    if (enemy->type == NodeType::OBSTACLE || enemy == goal) {
        enemy = grid.getNode(grid.getWidth()/2, grid.getHeight()/2); // Fallback
    }
    enemy->type = NodeType::ENEMY;

    int maxDepth = 4; // Lookahead (increased slightly due to Alpha-Beta efficiency)

    while (agent != goal && agent != enemy) {
        // --- Agent Turn (MinMax with Alpha-Beta) ---
        int bestVal = -std::numeric_limits<int>::max();
        Node* bestMove = agent;
        
        auto possibleMoves = grid.getNeighbors(agent);
        
        // If no moves, stuck
        if (possibleMoves.empty()) break;

        int alpha = -std::numeric_limits<int>::max();
        int beta = std::numeric_limits<int>::max();

        for (Node* move : possibleMoves) {
            // Agent moves, next is Enemy (minimizing)
            int val = minimax(grid, move, enemy, maxDepth, false, alpha, beta);
            
            if (val > bestVal) {
                bestVal = val;
                bestMove = move;
            }
            alpha = std::max(alpha, bestVal);
            // Root level pruning usually not applicable unless we have ordered moves
            // or if we stop after finding a winning move immediately.
        }
        
        // Execute Agent Move
        if (agent->type == NodeType::START) agent->type = NodeType::VISITED; // Leave trail
        else agent->type = NodeType::PATH;
        
        agent = bestMove;
        
        // Check Win
        if (agent == goal) {
            grid.print();
            UI::drawHeader("MinMax: Agent Wins!");
            UI::sleep(1000);
            return true;
        }
        // Check Loss (collision)
        if (agent == enemy) {
            UI::drawHeader("MinMax: Caught by Enemy!");
            return false;
        }
        
        // Mark new agent pos
        if (agent != goal) agent->type = NodeType::START; 

        if (visualize) {
            grid.print();
            UI::sleep(200);
        }

        // --- Enemy Turn (Simple Gradient Descent / Greedy) ---
        // Keeping enemy simple to allow the Agent to show off MinMax skills
        
        int bestEnemyVal = std::numeric_limits<int>::max();
        Node* bestEnemyMove = enemy;
        
        auto enemyMoves = grid.getNeighbors(enemy);
        for (Node* move : enemyMoves) {
            // Minimize Distance to Agent
            int dist = std::abs(move->x - agent->x) + std::abs(move->y - agent->y);
            if (dist < bestEnemyVal) {
                bestEnemyVal = dist;
                bestEnemyMove = move;
            }
        }
        
        // Execute Enemy Move
        enemy->type = NodeType::EMPTY; 
        enemy = bestEnemyMove;
        enemy->type = NodeType::ENEMY;
        
        if (agent == enemy) {
            grid.print();
            UI::drawHeader("MinMax: Caught by Enemy!");
            return false;
        }

        if (visualize) {
            grid.print();
            UI::sleep(200);
        }
    }

    return false;
}

int MinMax::minimax(Grid& grid, Node* agent, Node* enemy, int depth, bool isMaximizing, int alpha, int beta) {
    Node* goal = grid.getGoal();
    
    // Terminal States
    if (agent == goal) return 1000 + depth; // Prefer winning sooner
    if (agent == enemy) return -1000 - depth; // Prefer losing later
    if (depth == 0) return evaluate(agent, enemy, goal);

    if (isMaximizing) { // Agent
        int maxEval = -std::numeric_limits<int>::max();
        for (Node* neighbor : grid.getNeighbors(agent)) {
            int eval = minimax(grid, neighbor, enemy, depth - 1, false, alpha, beta);
            maxEval = std::max(maxEval, eval);
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break; // Beta Prune
        }
        return maxEval;
    } else { // Enemy
        int minEval = std::numeric_limits<int>::max();
        for (Node* neighbor : grid.getNeighbors(enemy)) {
            int eval = minimax(grid, agent, neighbor, depth - 1, true, alpha, beta);
            minEval = std::min(minEval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) break; // Alpha Prune
        }
        return minEval;
    }
}

int MinMax::evaluate(Node* agent, Node* enemy, Node* goal) {
    int distGoal = std::abs(agent->x - goal->x) + std::abs(agent->y - goal->y);
    int distEnemy = std::abs(agent->x - enemy->x) + std::abs(agent->y - enemy->y);
    
    int score = -distGoal * 10;
    if (distEnemy < 4) {
        score -= (4 - distEnemy) * 20; // Penalty for being close
    }
    return score;
}