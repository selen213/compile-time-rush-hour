#ifndef _MOVEVEHICLE_H
#define _MOVEVEHICLE_H

#include "CellType.h"
#include "Direction.h"
#include "GameBoard.h"
#include "TransposeList.h"

/**
 * @brief Represents a move operation for a vehicle on the game board
 * @tparam Type The type of cell/vehicle
 * @tparam Dir Direction of movement
 * @tparam Amount Number of steps to move
 */
template<CellType Type, Direction Dir, int Amount>
struct Move {
    static_assert(Type != EMPTY, "in Move: cell is empty");
    static constexpr CellType type = Type;
    static constexpr Direction direction = Dir;
    static constexpr int amount = Amount;
};

// Forward declarations
template<typename Row, int ColNum> 
struct FindCarLeftHelper;

template<typename Row, int ColNum, int Border>
struct FindCarRightHelper;

template<int ColNum, typename... T>
struct FindCarBounds;

template<typename RowList, int From, int To, Direction Dir>
struct MoveGivenCarOneStep;

template<typename RowList, int index, Direction Dir>
struct MoveCarOneStep;

template<int Ro, int Co, Direction Dir, typename ...T>
struct MoveOne;

template<typename B, int R1, int C1, Direction Dir, int A>
struct MoveVehicle_aux;

/**
 * @brief Helper to find the leftmost position of a vehicle in a row
 * @tparam Row The row to search in
 * @tparam ColNum Current column being checked
 */
template<typename... T, int ColNum>
struct FindCarLeftHelper<List<T...>, ColNum> {
    typedef typename GetAtIndex<ColNum, List<T...>>::value currCell;
    typedef typename GetAtIndex<ColNum-1, List<T...>>::value prevCell;
    // Check if this is the start of the car (different type from previous cell)
    static constexpr bool startOfCar = (currCell::type != prevCell::type);
    static constexpr int index = ConditionalInteger<startOfCar, ColNum, 
        FindCarLeftHelper<List<T...>, ColNum-1>::index>::value;
};

// Base case for left search
template<typename... T>
struct FindCarLeftHelper<List<T...>, 0> {
    static constexpr int index = 0;
};

/**
 * @brief Helper to find the rightmost position of a vehicle in a row
 * @tparam Row The row to search in
 * @tparam ColNum Current column being checked
 * @tparam Border The rightmost column index
 */
template<typename... T, int ColNum, int Border>
struct FindCarRightHelper<List<T...>, ColNum, Border> {
    typedef typename GetAtIndex<ColNum, List<T...>>::value currCell;
    typedef typename GetAtIndex<ColNum+1, List<T...>>::value nextCell;
    // Check if this is the end of the car (different type from next cell)
    static constexpr bool endOfCar = (currCell::type != nextCell::type);
    static constexpr int index = ConditionalInteger<endOfCar, ColNum,
        FindCarRightHelper<List<T...>, ColNum+1, Border>::index>::value;
};

// Base case for right search
template<typename... T, int Border>
struct FindCarRightHelper<List<T...>, Border, Border> {
    static constexpr int index = Border;
};

/**
 * @brief Finds both ends of a vehicle in a row
 * @tparam ColNum Starting column to check
 * @tparam T Row elements
 */
template<int ColNum, typename... T>
struct FindCarBounds<ColNum, List<T...>> {
    static constexpr int start = FindCarLeftHelper<List<T...>, ColNum>::index;
    static constexpr int end = FindCarRightHelper<List<T...>, ColNum, List<T...>::size - 1>::index;
};

/**
 * @brief Moves a vehicle one step in the specified direction
 * @tparam RowList The row containing the vehicle
 * @tparam From Starting position
 * @tparam To Ending position
 * @tparam Dir Direction of movement
 */
template<typename RowList, int From, int To>
struct MoveGivenCarOneStep<RowList, From, To, RIGHT> {
    typedef BoardCell<EMPTY, RIGHT, 0> emptyCell;
    typedef typename GetAtIndex<(To - 1), RowList>::value cell;
    typedef typename SetAtIndex<To, cell, RowList>::list newRow;
    typedef typename SetAtIndex<From, emptyCell, newRow>::list list;
};

template<typename RowList, int From, int To>
struct MoveGivenCarOneStep<RowList, From, To, LEFT> {
    typedef BoardCell<EMPTY, RIGHT, 0> emptyCell;
    typedef typename GetAtIndex<(From + 1), RowList>::value cell;
    typedef typename SetAtIndex<From, cell, RowList>::list newRow;
    typedef typename SetAtIndex<To, emptyCell, newRow>::list list;
};

/**
 * @brief Handles the logic for moving a car one step
 * @tparam RowList The row containing the vehicle
 * @tparam index Current position
 * @tparam Dir Direction of movement
 */
template<typename RowList, int index>
struct MoveCarOneStep<RowList, index, RIGHT> {
    static constexpr int start = FindCarBounds<index, RowList>::start;
    static constexpr int end = FindCarBounds<index, RowList>::end;
    static constexpr int Border = RowList::size;
    
    static_assert((start >= 0 && start < Border - 1), 
        "in MoveCarOneStep: car coordinates out of range");
    
    typedef typename GetAtIndex<end + 1, RowList>::value nextCell;
    static_assert((nextCell::type == EMPTY), 
        "in MoveCarOneStep: next cell is not empty");
    
    typedef typename MoveGivenCarOneStep<RowList, start, end + 1, RIGHT>::list list;
};

template<typename RowList, int index>
struct MoveCarOneStep<RowList, index, LEFT> {
    static constexpr int start = FindCarBounds<index, RowList>::start;
    static constexpr int end = FindCarBounds<index, RowList>::end;
    static constexpr int Border = RowList::size;
    
    static_assert((start >= 0 && start < Border - 1), 
        "in MoveCarOneStep: car coordinates out of range");
    
    typedef typename GetAtIndex<start - 1, RowList>::value nextCell;
    static_assert((nextCell::type == EMPTY), 
        "in MoveCarOneStep: next cell is not empty");
    
    typedef typename MoveGivenCarOneStep<RowList, start - 1, end, LEFT>::list list;
};

/**
 * @brief Updates a single row after moving a vehicle
 * @tparam Ro Row index
 * @tparam Co Column index
 * @tparam Dir Direction of movement
 * @tparam T Board rows
 */
template<typename ...T, int Ro, int Co, Direction Dir>
struct MoveOne<Ro, Co, Dir, List<T...>> {
    typedef typename GetAtIndex<Ro, List<T...>>::value rowList;
    typedef typename MoveCarOneStep<rowList, Co, Dir>::list newRow;
    typedef typename SetAtIndex<Ro, newRow, List<T...>>::list list;
};

/**
 * @brief Auxiliary struct for handling multiple-step vehicle movement
 */
template<typename B, int R1, int C1, Direction Dir, int A>
struct MoveVehicle_aux<GameBoard<B>, R1, C1, Dir, A> {
    typedef typename GameBoard<B>::board mainList;
    typedef typename MoveOne<R1, C1, Dir, mainList>::list newMainList;
    static constexpr int nextCol = ConditionalInteger<(Dir == RIGHT), C1 + 1, C1 - 1>::value;
    typedef typename MoveVehicle_aux<GameBoard<newMainList>, R1, nextCol, Dir, A - 1>::board board;
};

// Base cases for MoveVehicle_aux
template<typename B, int R1, int C1, Direction Dir>
struct MoveVehicle_aux<GameBoard<B>, R1, C1, Dir, 1> {
    typedef typename MoveOne<R1, C1, Dir, B>::list board;
};

template<typename B, int R1, int C1, Direction Dir>
struct MoveVehicle_aux<GameBoard<B>, R1, C1, Dir, 0> {
    typedef typename GameBoard<B>::board board;
};

/**
 * @brief Main interface for moving vehicles on the game board
 * @tparam B Game board type
 * @tparam Ro Row index
 * @tparam Co Column index
 * @tparam Dir Direction of movement
 * @tparam Amount Number of steps to move
 */
template<typename B, int Ro, int Co, Direction Dir, int Amount>
struct MoveVehicle;

// Specialization for RIGHT movement
template<typename B, int Ro, int Co, int Amount>
struct MoveVehicle<GameBoard<B>, Ro, Co, RIGHT, Amount> {
    static constexpr int len = GameBoard<B>::length;
    static constexpr int wid = GameBoard<B>::width;
    
    // Validate coordinates
    static_assert(0 <= Ro, "in MoveVehicle: Ro < 0");
    static_assert(len > Ro, "in MoveVehicle: Ro > len");
    static_assert(0 <= Co, "in MoveVehicle: Co < 0");
    static_assert(wid > Co, "in MoveVehicle: Co > wid");
    
    typedef typename GetAtIndex<Ro, B>::value rowList;
    typedef typename GetAtIndex<Co, rowList>::value cell;
    
    // Validate movement
    static_assert(cell::type != EMPTY, "in MoveVehicle: given cell is empty");
    static_assert(cell::direction == LEFT || cell::direction == RIGHT, 
        "in MoveVehicle: given cell cant move in given direction");
    
    typedef typename MoveVehicle_aux<GameBoard<B>, Ro, Co, RIGHT, Amount>::board mainList;
public:
    typedef GameBoard<mainList> board;
};

// Specialization for LEFT movement
template<typename B, int Ro, int Co, int Amount>
struct MoveVehicle<GameBoard<B>, Ro, Co, LEFT, Amount> {
    static constexpr int len = GameBoard<B>::length;
    static constexpr int wid = GameBoard<B>::width;
    
    static_assert(0 <= Ro, "in MoveVehicle: Ro < 0");
    static_assert(len > Ro, "in MoveVehicle: Ro > len");
    static_assert(0 <= Co, "in MoveVehicle: Co < 0");
    static_assert(wid > Co, "in MoveVehicle: Co > wid");
    
    typedef typename GetAtIndex<Ro, B>::value rowList;
    typedef typename GetAtIndex<Co, rowList>::value cell;
    
    static_assert(cell::type != EMPTY, "in MoveVehicle: given cell is empty");
    static_assert(cell::direction == LEFT || cell::direction == RIGHT,
        "in MoveVehicle: given cell cant move in given direction");
    
    typedef typename MoveVehicle_aux<GameBoard<B>, Ro, Co, LEFT, Amount>::board mainList;
    typedef GameBoard<mainList> board;
};

// Specialization for UP movement
template<typename B, int Ro, int Co, int Amount>
struct MoveVehicle<GameBoard<B>, Ro, Co, UP, Amount> {
    static constexpr int len = GameBoard<B>::length;
    static constexpr int wid = GameBoard<B>::width;
    
    static_assert(0 <= Ro, "in MoveVehicle: Ro < 0");
    static_assert(len > Ro, "in MoveVehicle: Ro > len");
    static_assert(0 <= Co, "in MoveVehicle: Co < 0");
    static_assert(wid > Co, "in MoveVehicle: Co > wid");
    
    typedef typename GetAtIndex<Ro, B>::value rowList;
    typedef typename GetAtIndex<Co, rowList>::value cell;
    
    static_assert(cell::type != EMPTY, "in MoveVehicle: given cell is empty");
    static_assert(cell::direction == UP || cell::direction == DOWN,
        "in MoveVehicle: given cell cant move in given direction");
    
    // Handle vertical movement by transposing the board
    typedef typename Transpose<B>::matrix rightToLeftBoard;
    typedef typename MoveVehicle_aux<GameBoard<rightToLeftBoard>, Co, Ro, LEFT, Amount>::board mainList;
    typedef typename Transpose<mainList>::matrix downToUpBoard;
    typedef GameBoard<downToUpBoard> board;
};

// Specialization for DOWN movement
template<typename B, int Ro, int Co, int Amount>
struct MoveVehicle<GameBoard<B>, Ro, Co, DOWN, Amount> {
    static constexpr int len = GameBoard<B>::length;
    static constexpr int wid = GameBoard<B>::width;
    
    static_assert(0 <= Ro, "in MoveVehicle: Ro < 0");
    static_assert(len > Ro, "in MoveVehicle: Ro > len");
    static_assert(0 <= Co, "in MoveVehicle: Co < 0");
    static_assert(wid > Co, "in MoveVehicle: Co > wid");
    
    typedef typename GetAtIndex<Ro, B>::value rowList;
    typedef typename GetAtIndex<Co, rowList>::value cell;
    
    static_assert(cell::type != EMPTY, "in MoveVehicle: given cell is empty");
    static_assert(cell::direction == UP || cell::direction == DOWN,
        "in MoveVehicle: given cell cant move in given direction");
    
    // Handle vertical movement by transposing the board
    typedef typename Transpose<B>::matrix rightToLeftBoard;
    typedef typename MoveVehicle_aux<GameBoard<rightToLeftBoard>, Co, Ro, RIGHT, Amount>::board mainList;
    typedef typename Transpose<mainList>::matrix downToUpBoard;
    typedef GameBoard<downToUpBoard> board;
};

#endif // _MOVEVEHICLE_H