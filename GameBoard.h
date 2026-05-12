#ifndef _GAMEBOARD_H
#define _GAMEBOARD_H

#include "List.h"

// General template declaration for GameBoard
template<typename T>
struct GameBoard;

template<typename... T>
struct GameBoard<List<T...>>
{
    typedef List<T...> board;
    static constexpr int width = List<T...>::head::size;
    static constexpr int length = List<T...>::size;

};

#endif //_GAMEBOARD_H
