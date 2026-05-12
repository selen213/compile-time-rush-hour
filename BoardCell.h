#ifndef _BOARDCELL_H
#define _BOARDCELL_H


#include "CellType.h"
#include "Direction.h"

template<CellType Type, Direction Dir, int Len>
struct BoardCell{
    constexpr static CellType type = Type;
    constexpr static Direction direction = Dir;
    constexpr static int length = Len;
};


#endif //_BOARDCELL_H
