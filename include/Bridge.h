#ifndef BRIDGE_H
#define BRIDGE_H

#include "Person.h"
#include <vector>
#include <memory>

/**
 * @brief Represents the bridge in the Bridge and Torch problem
 * 
 * Manages the state of people on both sides of the bridge and the torch location.
 * Provides functionality to move people across the bridge following the game rules.
 */
class Bridge {
private:
    std::vector<std::shared_ptr<Person>> people;  // All people in the problem
    bool torchOnLeftSide;                         // Current torch position
    int totalCrossingTime;                        // Accumulated crossing time

public:
    /**
     * @brief Constructor for Bridge
     */
    Bridge();

    /**
     * @brief Add a person to the bridge problem
     * @param person Shared pointer to the person to add
     */
    void addPerson(std::shared_ptr<Person> person);

    /**
     * @brief Get all people currently on the left side
     * @return Vector of people on the left side
     */
    std::vector<std::shared_ptr<Person>> getPeopleOnLeftSide() const;

    /**
     * @brief Get all people currently on the right side
     * @return Vector of people on the right side
     */
    std::vector<std::shared_ptr<Person>> getPeopleOnRightSide() const;

    /**
     * @brief Check if the torch is on the left side
     * @return True if torch is on left side, false otherwise
     */
    bool isTorchOnLeftSide() const { return torchOnLeftSide; }

    /**
     * @brief Get the total crossing time accumulated so far
     * @return Total crossing time in minutes
     */
    int getTotalCrossingTime() const { return totalCrossingTime; }

    /**
     * @brief Move one person across the bridge
     * @param personId ID of the person to move
     * @return True if the move was successful, false otherwise
     */
    bool movePerson(int personId);

    /**
     * @brief Move two people across the bridge together
     * @param personId1 ID of the first person
     * @param personId2 ID of the second person
     * @return True if the move was successful, false otherwise
     */
    bool moveTwoPeople(int personId1, int personId2);

    /**
     * @brief Check if all people have successfully crossed to the right side
     * @return True if all people are on the right side, false otherwise
     */
    bool isComplete() const;

    /**
     * @brief Reset the bridge to initial state
     */
    void reset();

    /**
     * @brief Get all people in the problem
     * @return Vector of all people
     */
    const std::vector<std::shared_ptr<Person>>& getAllPeople() const { return people; }

    /**
     * @brief Clear all people from the bridge
     */
    void clearPeople();

private:
    /**
     * @brief Find person by ID
     * @param personId ID to search for
     * @return Shared pointer to person if found, nullptr otherwise
     */
    std::shared_ptr<Person> findPersonById(int personId);

    /**
     * @brief Validate if people can cross together (must be on same side as torch)
     * @param person1 First person
     * @param person2 Second person (can be nullptr for single crossing)
     * @return True if the crossing is valid, false otherwise
     */
    bool canCross(std::shared_ptr<Person> person1, std::shared_ptr<Person> person2 = nullptr) const;
};

#endif // BRIDGE_H