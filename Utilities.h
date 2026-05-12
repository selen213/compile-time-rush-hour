#ifndef _UTILITIES_H
#define _UTILITIES_H

// General ConditionalSelector template
// Specializations will define the typedef
template<bool B, typename Tr, typename Fl>
struct Conditional;

// Specialization for true
template<typename Tr, typename Fl>
struct Conditional<true, Tr, Fl>{
    typedef Tr value;
};

// Specialization for false
template<typename Tr, typename Fl>
struct Conditional<false, Tr, Fl>{
    typedef Fl value;
};

// General ConditionalIntegerSelector template
// Specializations will define the value
template<bool B, int Tr, int Fl>
struct ConditionalInteger;

// Specialization for true
template<int Tr, int Fl>
struct ConditionalInteger<true, Tr, Fl>{
    typedef int value_type;
    static constexpr int value = Tr;
};

// Specialization for false
template<int Tr, int Fl>
struct ConditionalInteger<false, Tr, Fl>{
    typedef int value_type;
    static constexpr int value = Fl;
};

#endif //_UTILITIES_H
