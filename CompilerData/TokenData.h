//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: TokenData (Header)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#ifndef KEYWORD_LIST_H
#define KEYWORD_LIST_H

#include "../Includes/SyntaxLib.h"

Define Enums
    TOKEN_MODULE,
    TOKEN_INPUT,
    TOKEN_OUTPUT,
    TOKEN_WIRE,
    TOKEN_GATE,
    TOKEN_BUS,

    TOKEN_NOT,
    TOKEN_OR,
    TOKEN_AND,
    TOKEN_NAND,
    TOKEN_NOR,
    TOKEN_XOR,
    TOKEN_XNOR,

    DESCRIPTOR,
    SINGLE,

As TOKEN_ENUM Set

Define Struct
    Const char* Text;
    Const size_t Length;
    Const TOKEN_ENUM Type;
As TokenListEntry Set

Static Const TokenListEntry TOKEN_LIST[] = {
    { .Text = "Module", .Length = strlen("Module"), .Type = TOKEN_MODULE },
    { .Text = "Return", .Length = strlen("Output"), .Type = TOKEN_OUTPUT },
    { .Text = "Wire", .Length = strlen("Wire"), .Type = TOKEN_WIRE },

    { .Text = "NOT", .Length = strlen("NOT"), .Type = TOKEN_NOT },
    { .Text = "OR", .Length = strlen("OR"), .Type = TOKEN_OR },
    { .Text = "AND", .Length = strlen("AND"), .Type = TOKEN_AND },
    { .Text = "NAND", .Length = strlen("NAND"), .Type = TOKEN_NAND },
    { .Text = "NOR", .Length = strlen("NOR"), .Type = TOKEN_NOR },
    { .Text = "XOR", .Length = strlen("XOR"), .Type = TOKEN_XOR },
    { .Text = "XNOR", .Length = strlen("XNOR"), .Type = TOKEN_XNOR },
};

Static Const TokenListEntry DESCRIPTOR_ENTRY =  { .Text = "UNDEFINED_TOKEN", .Length = strlen("UNDEFINED_TOKEN"), .Type = DESCRIPTOR };
Static Const size_t TOKEN_COUNT = sizeof(TOKEN_LIST) / sizeof(TOKEN_LIST[0]);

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
};

#endif
