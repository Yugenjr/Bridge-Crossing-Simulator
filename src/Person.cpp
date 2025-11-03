#include "../include/Person.h"

Person::Person(int id, const std::string& name, int crossingTime)
    : id(id), name(name), crossingTime(crossingTime), isOnLeftSide(true) {
    // Initialize person on the left side of the bridge
}

void Person::crossBridge() {
    // Move person to the opposite side
    isOnLeftSide = !isOnLeftSide;
}

void Person::reset() {
    // Reset person to initial position (left side)
    isOnLeftSide = true;
}

std::string Person::toString() const {
    return name + " (" + std::to_string(crossingTime) + " min)";
}