#include <iostream>
#include <vector>
#include <memory>
#include <limits> // Added for numeric_limits
#include "Grid.hpp"
#include "UI.hpp"
#include "solvers/AStar.hpp"
#include "solvers/Greedy.hpp"
#include "solvers/HillClimbing.hpp"
#include "solvers/SimulatedAnnealing.hpp"
#include "solvers/MinMax.hpp"

void runSolver(SearchSolver& solver, Grid& grid) {
    grid.resetGrid();
    UI::clearScreen();
    UI::drawHeader("Running: " + solver.getName());
    
    bool found = solver.solve(grid, true);
    
    // Ensure final state is drawn (paths reconstructed, etc.)
    UI::clearScreen(); // Redraw completely to remove any artifacts (like "Temp: ..." lines)
    UI::drawHeader("Result: " + solver.getName());
    grid.print();

    // Print status below grid
    UI::setCursorPosition(0, grid.getHeight() + 6);
    if (found) {
        std::cout << UI::GREEN << "Target Reached!" << UI::RESET << std::endl;
    } else {
        std::cout << UI::RED << "Failed to find path / Target unreachable." << UI::RESET << std::endl;
    }
    
    std::cout << "Press ENTER to continue...";
    
    // Robust input clearing: 
    // We consume everything in the buffer until a newline is found, ensuring we start fresh.
    // However, if the buffer is already empty, this might block? 
    // No, cin.rdbuf()->in_avail() check is non-standard/unreliable across OS.
    // The safest flow for a menu loop:
    // Menu: cin >> choice; (leaves \n)
    // Here: ignore() consumes \n. get() waits for NEW enter.
    
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get(); 
}

int main() {
    Grid grid(20, 15);
    grid.initializeDefaultMap();
    
    // Solvers registry
    std::vector<std::unique_ptr<SearchSolver>> solvers;
    solvers.push_back(std::make_unique<HillClimbing>(false)); // Simple
    solvers.push_back(std::make_unique<HillClimbing>(true));  // Restart
    solvers.push_back(std::make_unique<SimulatedAnnealing>());
    solvers.push_back(std::make_unique<Greedy>());
    solvers.push_back(std::make_unique<AStar>());
    solvers.push_back(std::make_unique<MinMax>());

    bool running = true;
    while (running) {
        UI::clearScreen();
        UI::drawHeader("IABI - Grid World Search Algorithms");
        
        // Draw Mini Preview
        grid.print();

        std::cout << "\n" << UI::BOLD << "Opciones de Configuracion:" << UI::RESET << "\n";
        std::cout << "[C] Conectividad: " << (grid.is8Connected() ? (UI::CYAN + "8-Vecinos") : (UI::YELLOW + "4-Vecinos")) << UI::RESET << "\n";
        std::cout << "[R] Reiniciar Mapa (Limpiar caminos)\n";
        std::cout << "[Q] Salir\n\n";

        std::cout << UI::BOLD << "Seleccione Algoritmo:" << UI::RESET << "\n";
        for (size_t i = 0; i < solvers.size(); ++i) {
            std::cout << "[" << (i + 1) << "] " << solvers[i]->getName() << "\n";
        }

        std::cout << "\n> ";
        char choice;
        std::cin >> choice;
        
        // Handle numeric input for solvers
        if (isdigit(choice)) {
            int index = choice - '0' - 1;
            if (index >= 0 && index < (int)solvers.size()) {
                runSolver(*solvers[index], grid);
            }
        } else {
            choice = toupper(choice);
            switch(choice) {
                case 'Q': running = false; break;
                case 'C': grid.setConnectivity(!grid.is8Connected()); break;
                case 'R': grid.resetGrid(); break;
            }
        }
    }

    return 0;
}
