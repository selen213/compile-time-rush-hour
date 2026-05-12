#ifndef _LIST_H
#define _LIST_H

// Base case: Empty list
template<typename... Rest>
struct List;

template<>
struct List<> {
    static constexpr int size = 0; // Size of an empty list is 0
};

// General case: Non-empty list
template<typename T, typename... Rest>
struct List<T, Rest...> {
    typedef T head;                    // First element type
    typedef List<Rest...> next;        // List of the remaining elements
    static constexpr int size = sizeof...(Rest) + 1; // Size of the list
};

// PrependList: Adds an element to the beginning of a list
template <typename T, typename Rest>
struct PrependList;

template <typename T, typename... Rest>
struct PrependList<T, List<Rest...>> {
    typedef List<T, Rest...> list; // New list with T as the head
};

// GetAtIndex: Retrieves the type of the element at a specific index
template <int N, typename T>
struct GetAtIndex;

// Base case: Index 0, return the head of the list
template <typename T, typename... Rest>
struct GetAtIndex<0, List<T, Rest...>> {
    typedef T value; // Type at index 0
};

// Recursive case: Move to the next element
template <int N, typename T, typename... Rest>
struct GetAtIndex<N, List<T, Rest...>> {
    typedef typename GetAtIndex<N - 1, List<Rest...>>::value value;
};

// SetAtIndex: Replaces the type at a specific index with a new type
template <int N, typename newT, typename T>
struct SetAtIndex;

// Base case: Index 0, replace the head
template <typename newT, typename T, typename... Rest>
struct SetAtIndex<0, newT, List<T, Rest...>> {
    typedef List<newT, Rest...> list; // Replace the first element
};

// Recursive case: Traverse the list and rebuild it with the replacement
template <int N, typename newT, typename T, typename... Rest>
struct SetAtIndex<N, newT, List<T, Rest...>> {
    typedef typename PrependList<
        T, // Keep the current head
        typename SetAtIndex<N - 1, newT, List<Rest...>>::list // Recursively modify the rest
    >::list list;
};

#endif //_LIST_H
