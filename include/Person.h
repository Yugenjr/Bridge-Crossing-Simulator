#ifndef PERSON_H
#define PERSON_H

#include <string>

/**
 * @brief Represents a person in the Bridge and Torch problem
 * 
 * Each person has a unique ID, name, and crossing time.
 * The person can be on either side of the bridge (left or right).
 */
class Person {
private:
    int id;                    // Unique identifier for the person
    std::string name;          // Display name of the person
    int crossingTime;          // Time it takes for this person to cross the bridge
    bool isOnLeftSide;         // Current position: true = left side, false = right side

public:
    /**
     * @brief Constructor for Person
     * @param id Unique identifier
     * @param name Display name
     * @param crossingTime Time to cross bridge in minutes
     */
    Person(int id, const std::string& name, int crossingTime);

    // Getters
    int getId() const { return id; }
    std::string getName() const { return name; }
    int getCrossingTime() const { return crossingTime; }
    bool getIsOnLeftSide() const { return isOnLeftSide; }

    // Setters
    void setName(const std::string& name) { this->name = name; }
    void setCrossingTime(int time) { this->crossingTime = time; }
    void setIsOnLeftSide(bool leftSide) { this->isOnLeftSide = leftSide; }

    /**
     * @brief Move person to the opposite side of the bridge
     */
    void crossBridge();

    /**
     * @brief Reset person to initial position (left side)
     */
    void reset();

    /**
     * @brief Get string representation of the person
     * @return String with person's name and crossing time
     */
    std::string toString() const;
};

#endif // PERSON_H