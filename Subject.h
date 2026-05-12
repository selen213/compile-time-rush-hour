#ifndef _SUBJECT_H
#define _SUBJECT_H

#include <vector>
#include <algorithm> // For std::find
#include "Observer.h"
#include "OOP5EventException.h"

template<typename T>
class Subject {
private:
    std::vector<Observer<T>*> observers;

    // Helper function to find observer index
    int getIndex(Observer<T>& item) const {
        auto it = std::find(observers.begin(), observers.end(), &item);
        if (it != observers.end()) {
            return std::distance(observers.begin(), it);
        }
        return -1; // Not found
    }

public:
    // Constructor
    Subject() = default;

    // Delete copy constructor and assignment operator
    Subject(const Subject&) = delete;
    Subject& operator=(const Subject&) = delete;

    // Notify all observers
    void notify(const T& param) noexcept {
        for (auto observer : observers) {
            observer->handleEvent(param);
        }
    }

    // Add an observer
    void addObserver(Observer<T>& obs) {
        if (getIndex(obs) != -1) {
            throw ObserverAlreadyKnownToSubject();
        }
        observers.push_back(&obs);
    }

    // Remove an observer
    void removeObserver(Observer<T>& obs) {
        int index = getIndex(obs);
        if (index == -1) {
            throw ObserverUnknownToSubject();
        }
        observers.erase(observers.begin() + index);
    }

    // Overloaded operators for convenience
    Subject<T>& operator+=(Observer<T>& obs) {
        addObserver(obs);
        return *this;
    }

    Subject<T>& operator-=(Observer<T>& obs) {
        removeObserver(obs);
        return *this;
    }

    Subject<T>& operator()(const T& param) noexcept {
        notify(param);
        return *this;
    }
};

#endif //_SUBJECT_H
