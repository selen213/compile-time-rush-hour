#ifndef _RUSHHOUR_H
#define _RUSHHOUR_H

#include "./BoardCell.h"
#include "./CellType.h"
#include "./Utilities.h"
#include "./Direction.h"
#include "./GameBoard.h"
#include "./List.h"
#include "./MoveVehicle.h"

/**
 * @brief Rush Hour game logic implementation using template metaprogramming
 */

// Forward declarations
template<typename T, CellType Car> struct FindCarInRow;
template<typename T, CellType Car> struct FindCar;
template<typename Row, int ColNum, int Border> struct FindCarLastIndex;
template<typename T, int From, int To> struct isEmptyFromTo;
template<typename T> struct isRightPathEmpty;
template<typename B> struct CheckWin;
template<typename B, typename M> struct CheckSolution;

/**
 * @brief Finds a car in a single row
 * @tparam T List representing the row
 * @tparam Car Type of car to find
 */
template<CellType Car>
struct FindCarInRow<List<>, Car> {
    static constexpr bool result = false;
    static constexpr int colIndex = -1;
};

template<typename T, typename... Rest, CellType Car>
struct FindCarInRow<List<T, Rest...>, Car> {
    static constexpr bool result = 
        ConditionalInteger<(T::type == Car), true, 
            FindCarInRow<List<Rest...>, Car>::result>::value;
    static constexpr int colIndex = 
        ConditionalInteger<(T::type == Car), 0, 
            1 + FindCarInRow<List<Rest...>, Car>::colIndex>::value;
};

/**
 * @brief Finds a car on the entire board
 * @tparam T List representing the board
 * @tparam Car Type of car to find
 * @return Row and column indices of the car
 */
template<CellType Car>
struct FindCar<List<>, Car> {
    static constexpr bool result = false;
    static constexpr int rowIndex = -1;
    static constexpr int colIndex = -1;
};

template<typename T, typename... Rest, CellType Car>
struct FindCar<List<T, Rest...>, Car> {
    static constexpr bool result = 
        ConditionalInteger<(FindCarInRow<T, Car>::result), true, 
            FindCar<List<Rest...>, Car>::result>::value;
    static constexpr int rowIndex = 
        ConditionalInteger<(FindCarInRow<T, Car>::result), 0, 
            1 + FindCar<List<Rest...>, Car>::rowIndex>::value;
    static constexpr int colIndex = 
        ConditionalInteger<(FindCarInRow<T, Car>::result),
            (FindCarInRow<T, Car>::colIndex),
            FindCar<List<Rest...>, Car>::colIndex>::value;
};

/**
 * @brief Finds the rightmost position of a car
 * @tparam Row Row containing the car
 * @tparam ColNum Starting column
 * @tparam Border Rightmost valid column
 */
template<typename... T, int ColNum, int Border>
struct FindCarLastIndex<List<T...>, ColNum, Border> {
    typedef typename GetAtIndex<ColNum, List<T...>>::value currCell;
    typedef typename GetAtIndex<ColNum+1, List<T...>>::value nextCell;
    static constexpr bool endOfCar = (currCell::type != nextCell::type);
    static constexpr int index = 
        ConditionalInteger<endOfCar, ColNum,
            FindCarLastIndex<List<T...>, ColNum+1, Border>::index>::value;
};

// Base case for FindCarLastIndex
template<typename... T, int Border>
struct FindCarLastIndex<List<T...>, Border, Border> {
    static constexpr int index = Border;
};

/**
 * @brief Checks if cells between From and To are empty
 * @tparam T List representing the row
 * @tparam From Starting index
 * @tparam To Ending index
 */
template<typename T, typename... Rest, int From, int To>
struct isEmptyFromTo<List<T, Rest...>, From, To> {
    static constexpr bool result = 
        isEmptyFromTo<List<Rest...>, From - 1, To - 1>::result;
};

template<typename T, typename... Rest, int To>
struct isEmptyFromTo<List<T, Rest...>, 0, To> {
    static constexpr bool result = 
        ConditionalInteger<(T::type == EMPTY),
            isEmptyFromTo<List<Rest...>, 0, To - 1>::result,
            false>::value;
};

template<typename T, typename... Rest, int From>
struct isEmptyFromTo<List<T, Rest...>, From, 0> {
    static constexpr bool result = true;
};

template<typename T, typename... Rest>
struct isEmptyFromTo<List<T, Rest...>, 0, 0> {
    static constexpr bool result = (T::type == EMPTY);
};

/**
 * @brief Checks if path to the right of red car (X) is empty
 * @tparam T List representing the board
 */
template<>
struct isRightPathEmpty<List<>> {
    static constexpr bool result = true;
};

template<typename... T>
struct isRightPathEmpty<List<T...>> {
    static constexpr int size = List<T...>::head::size;
    
    // Find the red car (X)
    typedef FindCar<List<T...>, X> redCar;
    static constexpr int rowIndex = redCar::rowIndex;
    static constexpr int colIndex = redCar::colIndex;
    
    // Get the row containing the red car
    typedef typename GetAtIndex<rowIndex, List<T...>>::value rowList;
    
    // Find the last cell of the red car
    static constexpr int lastColIndex = 
        FindCarLastIndex<rowList, colIndex, size-1>::index;
    
    // Check if path to the right is empty
    static constexpr bool result = 
        isEmptyFromTo<rowList, lastColIndex+1, size-1>::result;
};

/**
 * @brief Checks if the game is in a winning state
 * @tparam B GameBoard to check
 */
template<typename B>
struct CheckWin<GameBoard<B>> {
    static constexpr bool result = isRightPathEmpty<B>::result;
};

/**
 * @brief Validates a solution sequence
 * @tparam B Initial GameBoard state
 * @tparam M List of moves to check
 */
template<typename B>
struct CheckSolution<GameBoard<B>, List<>> {
    static constexpr bool result = CheckWin<GameBoard<B>>::result;
};

template<typename B, typename M, typename... Rest>
struct CheckSolution<GameBoard<B>, List<M, Rest...>> {
    // Get coordinates of the car to move
    typedef FindCar<B, M::type> carCoors;
    static constexpr int Ro = carCoors::rowIndex;
    static constexpr int Co = carCoors::colIndex;
    static constexpr Direction Dir = M::direction;
    static constexpr int A = M::amount;

    // Execute the move and recursively check the rest of the solution
    typedef MoveVehicle<GameBoard<B>, Ro, Co, Dir, A> movedB;
    static constexpr bool result = 
        CheckSolution<typename movedB::board, List<Rest...>>::result;
};

#endif //_RUSHHOUR_H