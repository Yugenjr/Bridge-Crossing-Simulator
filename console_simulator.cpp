#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <iomanip>
#include <thread>
#include <chrono>
#include <cstdlib>

// Console-based Bridge and Torch Simulator
// Full functionality without Qt dependency

#include "../include/Person.h"
#include "../include/Bridge.h"
#include "../include/BridgeSolver.h"

class ConsoleSimulator {
private:
    std::shared_ptr<Bridge> bridge;
    Solution currentSolution;
    
public:
    ConsoleSimulator() : bridge(std::make_shared<Bridge>()) {}
    
    void clearScreen() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }
    
    void printHeader() {
        std::cout << "┌────────────────────────────────────────────────────────────┐\n";
        std::cout << "│          🌉 BRIDGE AND TORCH PROBLEM SIMULATOR 🔦          │\n";
        std::cout << "└────────────────────────────────────────────────────────────┘\n";
        std::cout << "\n";
    }
    
    void printBridge() {
        auto leftPeople = bridge->getPeopleOnLeftSide();
        auto rightPeople = bridge->getPeopleOnRightSide();
        
        std::cout << "Current Bridge State:\n";
        std::cout << "═══════════════════════════════════════════════════════════\n\n";
        
        // Left side
        std::cout << "LEFT SIDE:";
        if (leftPeople.empty()) {
            std::cout << " (empty)";
        } else {
            for (const auto& person : leftPeople) {
                std::cout << "  [" << person->getName() << ":" << person->getCrossingTime() << "min]";
            }
        }
        std::cout << "\n";
        
        // Bridge visualization
        std::cout << "           ";
        if (bridge->isTorchOnLeftSide()) std::cout << "🔦 ";
        else std::cout << "   ";
        std::cout << "═══════════════════════";
        if (!bridge->isTorchOnLeftSide()) std::cout << " 🔦";
        else std::cout << "   ";
        std::cout << "\n";
        
        std::cout << "           🏞️  B R I D G E  🏞️\n";
        std::cout << "              ═══════════════════════\n";
        
        // Right side
        std::cout << "RIGHT SIDE:";
        if (rightPeople.empty()) {
            std::cout << " (empty)";
        } else {
            for (const auto& person : rightPeople) {
                std::cout << "  [" << person->getName() << ":" << person->getCrossingTime() << "min]";
            }
        }
        std::cout << "\n\n";
        
        std::cout << "Total crossing time so far: " << bridge->getTotalCrossingTime() << " minutes\n";
        std::cout << "Torch location: " << (bridge->isTorchOnLeftSide() ? "LEFT" : "RIGHT") << " side\n\n";
    }
    
    void setupProblem() {
        int numPeople;
        
        std::cout << "📝 PROBLEM SETUP\n";
        std::cout << "═══════════════\n\n";
        
        do {
            std::cout << "Enter number of people (1-4): ";
            std::cin >> numPeople;
            if (numPeople < 1 || numPeople > 4) {
                std::cout << "❌ Please enter a number between 1 and 4.\n";
            }
        } while (numPeople < 1 || numPeople > 4);
        
        bridge->clearPeople();
        
        std::cout << "\nEnter crossing times for each person:\n";
        for (int i = 0; i < numPeople; i++) {
            int time;
            char personName = 'A' + i;
            
            do {
                std::cout << "Person " << personName << " crossing time (1-99 minutes): ";
                std::cin >> time;
                if (time < 1 || time > 99) {
                    std::cout << "❌ Please enter a time between 1 and 99 minutes.\n";
                }
            } while (time < 1 || time > 99);
            
            std::string name = "Person ";
            name += personName;
            auto person = std::make_shared<Person>(i, name, time);
            bridge->addPerson(person);
        }
        
        std::cout << "\n✅ Problem setup complete!\n\n";
    }
    
    void showSolution() {
        currentSolution = BridgeSolver::findOptimalSolution(*bridge);
        
        if (currentSolution.steps.empty()) {
            std::cout << "❌ Could not find a solution!\n";
            return;
        }
        
        std::cout << "🎯 OPTIMAL SOLUTION FOUND!\n";
        std::cout << "═══════════════════════════\n\n";
        std::cout << "⏱️  Minimum total time: " << currentSolution.totalTime << " minutes\n";
        std::cout << "📋 Number of steps: " << currentSolution.steps.size() << "\n\n";
        
        std::cout << "STEP-BY-STEP SOLUTION:\n";
        std::cout << "─────────────────────────\n";
        
        for (size_t i = 0; i < currentSolution.steps.size(); i++) {
            const auto& step = currentSolution.steps[i];
            std::cout << std::setw(2) << (i + 1) << ". " 
                      << step.description 
                      << " (⏱️ " << step.stepTime << " min)\n";
        }
        std::cout << "\n";
    }
    
    void animateSimulation() {
        if (currentSolution.steps.empty()) {
            std::cout << "❌ No solution to animate. Please generate a solution first.\n";
            return;
        }
        
        std::cout << "🎬 STARTING ANIMATED SIMULATION\n";
        std::cout << "══════════════════════════════\n\n";
        std::cout << "Press Enter to continue through each step...\n\n";
        
        // Reset bridge to initial state
        bridge->reset();
        
        // Show initial state
        std::cout << "INITIAL STATE:\n";
        printBridge();
        std::cout << "Press Enter to start...";
        std::cin.ignore();
        std::cin.get();
        
        // Execute each step with animation
        for (size_t i = 0; i < currentSolution.steps.size(); i++) {
            clearScreen();
            printHeader();
            
            const auto& step = currentSolution.steps[i];
            
            std::cout << "🎬 STEP " << (i + 1) << " OF " << currentSolution.steps.size() << "\n";
            std::cout << "═══════════════════════════════════════\n\n";
            std::cout << "➡️  " << step.description << "\n";
            std::cout << "⏱️  Time for this step: " << step.stepTime << " minutes\n\n";
            
            // Execute the step
            if (step.personIds.size() == 1) {
                bridge->movePerson(step.personIds[0]);
            } else if (step.personIds.size() == 2) {
                bridge->moveTwoPeople(step.personIds[0], step.personIds[1]);
            }
            
            printBridge();
            
            if (i < currentSolution.steps.size() - 1) {
                std::cout << "Press Enter for next step...";
                std::cin.get();
            }
        }
        
        std::cout << "🎉 SIMULATION COMPLETE!\n";
        std::cout << "═══════════════════════\n\n";
        std::cout << "✅ All people have successfully crossed the bridge!\n";
        std::cout << "⏱️  Total time: " << bridge->getTotalCrossingTime() << " minutes\n";
        std::cout << "🏆 This is the optimal solution!\n\n";
    }
    
    void showMenu() {
        int choice;
        
        do {
            clearScreen();
            printHeader();
            
            std::cout << "🎮 MAIN MENU\n";
            std::cout << "═══════════\n\n";
            std::cout << "1. 📝 Setup New Problem\n";
            std::cout << "2. 🎯 Generate Optimal Solution\n";
            std::cout << "3. 🎬 Animate Simulation\n";
            std::cout << "4. 🔍 View Current State\n";
            std::cout << "5. 🏃 Run Example Problems\n";
            std::cout << "6. ❌ Exit\n\n";
            std::cout << "Enter your choice (1-6): ";
            
            std::cin >> choice;
            
            switch (choice) {
                case 1:
                    clearScreen();
                    printHeader();
                    setupProblem();
                    std::cout << "Press Enter to continue...";
                    std::cin.ignore();
                    std::cin.get();
                    break;
                    
                case 2:
                    clearScreen();
                    printHeader();
                    if (bridge->getAllPeople().empty()) {
                        std::cout << "❌ Please setup a problem first!\n\n";
                    } else {
                        showSolution();
                    }
                    std::cout << "Press Enter to continue...";
                    std::cin.ignore();
                    std::cin.get();
                    break;
                    
                case 3:
                    animateSimulation();
                    std::cout << "Press Enter to continue...";
                    std::cin.get();
                    break;
                    
                case 4:
                    clearScreen();
                    printHeader();
                    if (bridge->getAllPeople().empty()) {
                        std::cout << "❌ No problem setup yet!\n\n";
                    } else {
                        printBridge();
                    }
                    std::cout << "Press Enter to continue...";
                    std::cin.ignore();
                    std::cin.get();
                    break;
                    
                case 5:
                    runExampleProblems();
                    break;
                    
                case 6:
                    std::cout << "\n👋 Thank you for using Bridge and Torch Simulator!\n";
                    std::cout << "   Made with ❤️  for educational purposes.\n\n";
                    break;
                    
                default:
                    std::cout << "❌ Invalid choice. Please enter 1-6.\n";
                    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
                    break;
            }
            
        } while (choice != 6);
    }
    
    void runExampleProblems() {
        clearScreen();
        printHeader();
        
        std::cout << "📚 EXAMPLE PROBLEMS\n";
        std::cout << "══════════════════\n\n";
        
        // Example 1: Classic problem
        std::cout << "🔥 Example 1: Classic Problem (1, 2, 5, 10 minutes)\n";
        std::cout << "─────────────────────────────────────────────────\n";
        Bridge example1;
        example1.addPerson(std::make_shared<Person>(0, "Person A", 1));
        example1.addPerson(std::make_shared<Person>(1, "Person B", 2));
        example1.addPerson(std::make_shared<Person>(2, "Person C", 5));
        example1.addPerson(std::make_shared<Person>(3, "Person D", 10));
        
        Solution sol1 = BridgeSolver::findOptimalSolution(example1);
        std::cout << "⏱️  Optimal time: " << sol1.totalTime << " minutes\n";
        std::cout << "📋 Steps:\n";
        for (size_t i = 0; i < sol1.steps.size(); i++) {
            std::cout << "   " << (i + 1) << ". " << sol1.steps[i].description 
                      << " (" << sol1.steps[i].stepTime << " min)\n";
        }
        
        std::cout << "\n🔄 Example 2: Even Distribution (1, 2, 3, 4 minutes)\n";
        std::cout << "───────────────────────────────────────────────────\n";
        Bridge example2;
        example2.addPerson(std::make_shared<Person>(0, "Person A", 1));
        example2.addPerson(std::make_shared<Person>(1, "Person B", 2));
        example2.addPerson(std::make_shared<Person>(2, "Person C", 3));
        example2.addPerson(std::make_shared<Person>(3, "Person D", 4));
        
        Solution sol2 = BridgeSolver::findOptimalSolution(example2);
        std::cout << "⏱️  Optimal time: " << sol2.totalTime << " minutes\n";
        std::cout << "📋 Steps:\n";
        for (size_t i = 0; i < sol2.steps.size(); i++) {
            std::cout << "   " << (i + 1) << ". " << sol2.steps[i].description 
                      << " (" << sol2.steps[i].stepTime << " min)\n";
        }
        
        std::cout << "\n⚡ Example 3: Three People (2, 4, 8 minutes)\n";
        std::cout << "────────────────────────────────────────────\n";
        Bridge example3;
        example3.addPerson(std::make_shared<Person>(0, "Person A", 2));
        example3.addPerson(std::make_shared<Person>(1, "Person B", 4));
        example3.addPerson(std::make_shared<Person>(2, "Person C", 8));
        
        Solution sol3 = BridgeSolver::findOptimalSolution(example3);
        std::cout << "⏱️  Optimal time: " << sol3.totalTime << " minutes\n";
        std::cout << "📋 Steps:\n";
        for (size_t i = 0; i < sol3.steps.size(); i++) {
            std::cout << "   " << (i + 1) << ". " << sol3.steps[i].description 
                      << " (" << sol3.steps[i].stepTime << " min)\n";
        }
        
        std::cout << "\n💡 These examples demonstrate the algorithm's ability to find\n";
        std::cout << "   optimal solutions for different problem configurations!\n\n";
        
        std::cout << "Press Enter to continue...";
        std::cin.ignore();
        std::cin.get();
    }
};

int main() {
    try {
        ConsoleSimulator simulator;
        simulator.showMenu();
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "❌ Unknown error occurred" << std::endl;
        return 1;
    }
    
    return 0;
}