#include "../include/Bridge.h"
#include <algorithm>

Bridge::Bridge() : torchOnLeftSide(true), totalCrossingTime(0) {
    // Initialize bridge with torch on left side and zero crossing time
}

void Bridge::addPerson(std::shared_ptr<Person> person) {
    if (person) {
        people.push_back(person);
    }
}

std::vector<std::shared_ptr<Person>> Bridge::getPeopleOnLeftSide() const {
    std::vector<std::shared_ptr<Person>> leftSide;
    for (const auto& person : people) {
        if (person->getIsOnLeftSide()) {
            leftSide.push_back(person);
        }
    }
    return leftSide;
}

std::vector<std::shared_ptr<Person>> Bridge::getPeopleOnRightSide() const {
    std::vector<std::shared_ptr<Person>> rightSide;
    for (const auto& person : people) {
        if (!person->getIsOnLeftSide()) {
            rightSide.push_back(person);
        }
    }
    return rightSide;
}

bool Bridge::movePerson(int personId) {
    auto person = findPersonById(personId);
    if (!person || !canCross(person)) {
        return false;
    }

    // Move the person and torch
    person->crossBridge();
    torchOnLeftSide = !torchOnLeftSide;
    
    // Add crossing time
    totalCrossingTime += person->getCrossingTime();
    
    return true;
}

bool Bridge::moveTwoPeople(int personId1, int personId2) {
    auto person1 = findPersonById(personId1);
    auto person2 = findPersonById(personId2);
    
    if (!person1 || !person2 || !canCross(person1, person2)) {
        return false;
    }

    // Move both people and torch
    person1->crossBridge();
    person2->crossBridge();
    torchOnLeftSide = !torchOnLeftSide;
    
    // Add crossing time (maximum of the two people)
    int crossingTime = std::max(person1->getCrossingTime(), person2->getCrossingTime());
    totalCrossingTime += crossingTime;
    
    return true;
}

bool Bridge::isComplete() const {
    // Check if all people are on the right side
    for (const auto& person : people) {
        if (person->getIsOnLeftSide()) {
            return false;
        }
    }
    return true;
}

void Bridge::reset() {
    // Reset all people to left side
    for (auto& person : people) {
        person->reset();
    }
    
    // Reset torch to left side and clear crossing time
    torchOnLeftSide = true;
    totalCrossingTime = 0;
}

void Bridge::clearPeople() {
    people.clear();
    reset();
}

std::shared_ptr<Person> Bridge::findPersonById(int personId) {
    auto it = std::find_if(people.begin(), people.end(),
        [personId](const std::shared_ptr<Person>& person) {
            return person->getId() == personId;
        });
    
    return (it != people.end()) ? *it : nullptr;
}

bool Bridge::canCross(std::shared_ptr<Person> person1, std::shared_ptr<Person> person2) const {
    if (!person1) {
        return false;
    }

    // Check if person1 is on the same side as the torch
    if (person1->getIsOnLeftSide() != torchOnLeftSide) {
        return false;
    }

    // If there's a second person, check they're also on the same side as the torch
    if (person2) {
        if (person2->getIsOnLeftSide() != torchOnLeftSide) {
            return false;
        }
        
        // Make sure it's not the same person
        if (person1->getId() == person2->getId()) {
            return false;
        }
    }

    return true;
}