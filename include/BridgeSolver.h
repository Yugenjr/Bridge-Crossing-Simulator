#ifndef BRIDGESOLVER_H
#define BRIDGESOLVER_H

#include "Bridge.h"
#include <vector>
#include <string>

/**
 * @brief Structure to represent a single crossing step
 */
struct CrossingStep {
    std::vector<int> personIds;    // IDs of people crossing (1 or 2 people)
    bool torchDirection;           // True = left to right, false = right to left
    int stepTime;                  // Time taken for this step
    std::string description;       // Human-readable description of the step

    CrossingStep(const std::vector<int>& ids, bool direction, int time, const std::string& desc)
        : personIds(ids), torchDirection(direction), stepTime(time), description(desc) {}
};

/**
 * @brief Structure to represent a complete solution
 */
struct Solution {
    std::vector<CrossingStep> steps;  // Sequence of crossing steps
    int totalTime;                    // Total time for the solution
    bool isOptimal;                   // Whether this is the optimal solution

    Solution() : totalTime(0), isOptimal(false) {}
};

/**
 * @brief Solver for the Bridge and Torch problem
 * 
 * Implements algorithms to find the optimal solution for getting all people
 * across the bridge in minimum time.
 */
class BridgeSolver {
public:
    /**
     * @brief Find the optimal solution for the given bridge configuration
     * @param bridge The bridge with people to solve for
     * @return Solution containing the optimal sequence of moves
     */
    static Solution findOptimalSolution(const Bridge& bridge);

    /**
     * @brief Calculate minimum time using the two-strategy approach
     * @param times Vector of crossing times (must be sorted)
     * @param solution Output parameter to store the solution steps
     * @return Minimum crossing time
     */
    static int calculateMinimumTime(std::vector<int> times, Solution& solution);

private:
    /**
     * @brief Strategy 1: Send two fastest, fastest returns, send two slowest, second fastest returns
     * @param times Sorted crossing times
     * @param solution Output parameter to store the solution steps
     * @return Total time for this strategy
     */
    static int strategy1(const std::vector<int>& times, Solution& solution);

    /**
     * @brief Strategy 2: Send fastest with each slow person individually
     * @param times Sorted crossing times
     * @param solution Output parameter to store the solution steps
     * @return Total time for this strategy
     */
    static int strategy2(const std::vector<int>& times, Solution& solution);

    /**
     * @brief Create person names based on crossing times
     * @param times Vector of crossing times
     * @return Vector of person names
     */
    static std::vector<std::string> createPersonNames(const std::vector<int>& times);

    /**
     * @brief Generate description for a crossing step
     * @param personIds IDs of people crossing
     * @param times Crossing times of all people
     * @param names Names of all people
     * @param torchDirection Direction of torch movement
     * @return Human-readable description
     */
    static std::string generateStepDescription(const std::vector<int>& personIds, 
                                             const std::vector<int>& times,
                                             const std::vector<std::string>& names,
                                             bool torchDirection);
};

#endif // BRIDGESOLVER_H