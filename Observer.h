#ifndef _OBSERVER_H
#define _OBSERVER_H


template<typename T>
class Observer {
public:
    Observer() = default;
    virtual void handleEvent(const T&) = 0;
};

#endif //_OBSERVER_H
