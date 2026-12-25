//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: CharacterData (Header)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#ifndef CHARACTER_DATA_H
#define CHARACTER_DATA_H

#include "../Includes/SyntaxLib.h"

Define Enums
    INVALID,
    NUMBER,
    LETTER,
    COMMA,
    OPEN_PARENTHESIS,
    CLOSE_PARENTHESIS,
    OPEN_BRACKET,
    CLOSE_BRACKET,
As CHARACTER_CLASS Set

Static Const uint8_t CHARACTER_CLASS_TABLE[256] = {
    ['\0'] = INVALID, ['\t'] = INVALID, ['\n'] = INVALID, ['\v'] = INVALID, ['\r'] = INVALID, [' '] = INVALID,

    ['('] = OPEN_PARENTHESIS, [')'] = CLOSE_PARENTHESIS, ['['] = OPEN_BRACKET, [']'] = CLOSE_BRACKET, [','] = COMMA,
 
    ['0'] = NUMBER, ['1'] = NUMBER, ['2'] = NUMBER, ['3'] = NUMBER, ['4'] = NUMBER, ['5'] = NUMBER, ['6'] = NUMBER, ['7'] = NUMBER, ['8'] = NUMBER, ['9'] = NUMBER,
    
    ['a'] = LETTER, ['b'] = LETTER, ['c'] = LETTER, ['d'] = LETTER, ['e'] = LETTER, ['f'] = LETTER, ['g'] = LETTER, ['h'] = LETTER, ['j'] = LETTER, ['i'] = LETTER, ['k'] = LETTER,
    ['l'] = LETTER, ['m'] = LETTER, ['n'] = LETTER, ['o'] = LETTER, ['u'] = LETTER, ['p'] = LETTER, ['q'] = LETTER, ['r'] = LETTER, ['s'] = LETTER, ['t'] = LETTER, 
    ['x'] = LETTER, ['y'] = LETTER, ['z'] = LETTER, ['v'] = LETTER, ['w'] = LETTER,

    ['A'] = LETTER, ['B'] = LETTER, ['C'] = LETTER, ['D'] = LETTER, ['E'] = LETTER, ['F'] = LETTER, ['G'] = LETTER, ['H'] = LETTER, ['J'] = LETTER, ['I'] = LETTER, ['K'] = LETTER,
    ['L'] = LETTER, ['M'] = LETTER, ['N'] = LETTER, ['O'] = LETTER, ['U'] = LETTER, ['P'] = LETTER, ['Q'] = LETTER, ['R'] = LETTER, ['S'] = LETTER, ['T'] = LETTER, 
    ['X'] = LETTER, ['Y'] = LETTER, ['Z'] = LETTER, ['V'] = LETTER, ['W'] = LETTER,

    ['_'] = LETTER,
};

#endif
