#include "../include/BridgeSolver.h"
#include <algorithm>
#include <sstream>

Solution BridgeSolver::findOptimalSolution(const Bridge& bridge) {
    Solution solution;
    
    // Get crossing times from all people
    std::vector<int> times;
    const auto& people = bridge.getAllPeople();
    
    for (const auto& person : people) {
        times.push_back(person->getCrossingTime());
    }
    
    if (times.empty()) {
        return solution;
    }
    
    // Calculate minimum time and get the solution
    solution.totalTime = calculateMinimumTime(times, solution);
    solution.isOptimal = true;
    
    return solution;
}

int BridgeSolver::calculateMinimumTime(std::vector<int> times, Solution& solution) {
    if (times.size() <= 2) {
        // Base case: 1 or 2 people
        if (times.size() == 1) {
            solution.steps.push_back(CrossingStep({0}, true, times[0], 
                "Person A (" + std::to_string(times[0]) + " min) crosses"));
            return times[0];
        } else {
            int maxTime = std::max(times[0], times[1]);
            solution.steps.push_back(CrossingStep({0, 1}, true, maxTime,
                "Person A (" + std::to_string(times[0]) + " min) and Person B (" + 
                std::to_string(times[1]) + " min) cross together"));
            return maxTime;
        }
    }
    
    // Sort times for strategy comparison
    std::sort(times.begin(), times.end());
    
    // Try both strategies and pick the better one
    Solution strategy1Solution, strategy2Solution;
    int time1 = strategy1(times, strategy1Solution);
    int time2 = strategy2(times, strategy2Solution);
    
    if (time1 <= time2) {
        solution = strategy1Solution;
        return time1;
    } else {
        solution = strategy2Solution;
        return time2;
    }
}

int BridgeSolver::strategy1(const std::vector<int>& times, Solution& solution) {
    // Strategy 1: Send two fastest, fastest returns, send two slowest, second fastest returns
    // This is optimal when the two slowest are much slower than the two fastest
    
    std::vector<int> remainingTimes = times;
    std::vector<std::string> names = createPersonNames(times);
    int totalTime = 0;
    
    while (remainingTimes.size() > 3) {
        int n = remainingTimes.size();
        
        // Send two fastest across
        int crossTime1 = std::max(remainingTimes[0], remainingTimes[1]);
        totalTime += crossTime1;
        solution.steps.push_back(CrossingStep({0, 1}, true, crossTime1,
            generateStepDescription({0, 1}, remainingTimes, names, true)));
        
        // Fastest returns
        totalTime += remainingTimes[0];
        solution.steps.push_back(CrossingStep({0}, false, remainingTimes[0],
            generateStepDescription({0}, remainingTimes, names, false)));
        
        // Send two slowest across
        int crossTime2 = std::max(remainingTimes[n-2], remainingTimes[n-1]);
        totalTime += crossTime2;
        solution.steps.push_back(CrossingStep({n-2, n-1}, true, crossTime2,
            generateStepDescription({n-2, n-1}, remainingTimes, names, true)));
        
        // Second fastest returns
        totalTime += remainingTimes[1];
        solution.steps.push_back(CrossingStep({1}, false, remainingTimes[1],
            generateStepDescription({1}, remainingTimes, names, false)));
        
        // Remove the two slowest from remaining times
        remainingTimes.erase(remainingTimes.end() - 2, remainingTimes.end());
        names.erase(names.end() - 2, names.end());
    }
    
    // Handle remaining people
    if (remainingTimes.size() == 3) {
        // Send fastest and second fastest
        int crossTime = std::max(remainingTimes[0], remainingTimes[1]);
        totalTime += crossTime;
        solution.steps.push_back(CrossingStep({0, 1}, true, crossTime,
            generateStepDescription({0, 1}, remainingTimes, names, true)));
        
        // Fastest returns
        totalTime += remainingTimes[0];
        solution.steps.push_back(CrossingStep({0}, false, remainingTimes[0],
            generateStepDescription({0}, remainingTimes, names, false)));
        
        // Send fastest and slowest
        crossTime = std::max(remainingTimes[0], remainingTimes[2]);
        totalTime += crossTime;
        solution.steps.push_back(CrossingStep({0, 2}, true, crossTime,
            generateStepDescription({0, 2}, remainingTimes, names, true)));
    } else if (remainingTimes.size() == 2) {
        // Send both remaining
        int crossTime = std::max(remainingTimes[0], remainingTimes[1]);
        totalTime += crossTime;
        solution.steps.push_back(CrossingStep({0, 1}, true, crossTime,
            generateStepDescription({0, 1}, remainingTimes, names, true)));
    }
    
    return totalTime;
}

int BridgeSolver::strategy2(const std::vector<int>& times, Solution& solution) {
    // Strategy 2: Fastest person shuttles everyone across one by one
    // This is optimal when there's one very fast person and others are similar
    
    std::vector<int> remainingTimes = times;
    std::vector<std::string> names = createPersonNames(times);
    int totalTime = 0;
    
    while (remainingTimes.size() > 2) {
        int n = remainingTimes.size();
        
        // Send fastest with slowest
        int crossTime = std::max(remainingTimes[0], remainingTimes[n-1]);
        totalTime += crossTime;
        solution.steps.push_back(CrossingStep({0, n-1}, true, crossTime,
            generateStepDescription({0, n-1}, remainingTimes, names, true)));
        
        // Fastest returns
        totalTime += remainingTimes[0];
        solution.steps.push_back(CrossingStep({0}, false, remainingTimes[0],
            generateStepDescription({0}, remainingTimes, names, false)));
        
        // Remove the slowest
        remainingTimes.erase(remainingTimes.end() - 1);
        names.erase(names.end() - 1);
    }
    
    // Send the last two
    if (remainingTimes.size() == 2) {
        int crossTime = std::max(remainingTimes[0], remainingTimes[1]);
        totalTime += crossTime;
        solution.steps.push_back(CrossingStep({0, 1}, true, crossTime,
            generateStepDescription({0, 1}, remainingTimes, names, true)));
    }
    
    return totalTime;
}

std::vector<std::string> BridgeSolver::createPersonNames(const std::vector<int>& times) {
    std::vector<std::string> names;
    char letter = 'A';
    
    for (size_t i = 0; i < times.size(); i++) {
        names.push_back(std::string(1, letter + i));
    }
    
    return names;
}

std::string BridgeSolver::generateStepDescription(const std::vector<int>& personIds, 
                                                const std::vector<int>& times,
                                                const std::vector<std::string>& names,
                                                bool torchDirection) {
    std::stringstream ss;
    
    if (personIds.size() == 1) {
        int id = personIds[0];
        ss << "Person " << names[id] << " (" << times[id] << " min) ";
        ss << (torchDirection ? "crosses to right side" : "returns to left side");
    } else if (personIds.size() == 2) {
        int id1 = personIds[0];
        int id2 = personIds[1];
        ss << "Person " << names[id1] << " (" << times[id1] << " min) and ";
        ss << "Person " << names[id2] << " (" << times[id2] << " min) ";
        ss << (torchDirection ? "cross together to right side" : "return together to left side");
    }
    
    return ss.str();
}