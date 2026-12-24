//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: PreprocessingData (Header)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#ifndef CHARACTER_DATA_H
#define CHARACTER_DATA_H

#include "../Includes/SyntaxLib.h"

Define Enums
    INVALID,
    VALID,
As PATH_CHARACTER_CLASS Set

Static Const uint8_t PATH_CHARACTER_CLASS_TABLE[256] = {
    ['\t'] = INVALID, ['\v'] = INVALID, ['\r'] = INVALID, [' '] = INVALID,

    ['.'] = VALID, ['/'] = INVALID,

    ['0'] = VALID, ['1'] = VALID, ['2'] = VALID, ['3'] = VALID, ['4'] = VALID, ['5'] = VALID, ['6'] = VALID, ['7'] = VALID, ['8'] = VALID, ['9'] = VALID,
    
    ['a'] = VALID, ['b'] = VALID, ['c'] = VALID, ['d'] = VALID, ['e'] = VALID, ['f'] = VALID, ['g'] = VALID, ['h'] = VALID, ['j'] = VALID, ['i'] = VALID, ['k'] = VALID,
    ['l'] = VALID, ['m'] = VALID, ['n'] = VALID, ['o'] = VALID, ['u'] = VALID, ['p'] = VALID, ['q'] = VALID, ['r'] = VALID, ['s'] = VALID, ['t'] = VALID, 
    ['x'] = VALID, ['y'] = VALID, ['z'] = VALID, ['v'] = VALID, ['w'] = VALID,

    ['A'] = VALID, ['B'] = VALID, ['C'] = VALID, ['D'] = VALID, ['E'] = VALID, ['F'] = VALID, ['G'] = VALID, ['H'] = VALID, ['J'] = VALID, ['I'] = VALID, ['K'] = VALID,
    ['L'] = VALID, ['M'] = VALID, ['N'] = VALID, ['O'] = VALID, ['U'] = VALID, ['P'] = VALID, ['Q'] = VALID, ['R'] = VALID, ['S'] = VALID, ['T'] = VALID, 
    ['X'] = VALID, ['Y'] = VALID, ['Z'] = VALID, ['V'] = VALID, ['W'] = VALID,
};

#endif
