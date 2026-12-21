//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: KeywordList (Header)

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

As TokenType Set

Define Struct
    Const char* Text;
    TokenType Type;
As KeywordEntry Set

Const KeywordEntry KEYWORD_LIST[] = {
    { .Text = "Module", .Type = TOKEN_MODULE },
    { .Text = "Input", .Type = TOKEN_INPUT },
    { .Text = "Output", .Type = TOKEN_OUTPUT },
    
    { .Text = "Wire", .Type = TOKEN_WIRE },
    { .Text = "Bus", .Type = TOKEN_BUS },

    { .Text = "NOT", .Type = TOKEN_NOT },
    { .Text = "OR", .Type = TOKEN_OR },
    { .Text = "AND", .Type = TOKEN_AND },
    { .Text = "NAND", .Type = TOKEN_NAND },
    { .Text = "NOR", .Type = TOKEN_NOR },
    { .Text = "XOR", .Type = TOKEN_XOR },
    { .Text = "XNOR", .Type = TOKEN_XNOR },
};

Const size_t KEYWORD_COUNT = sizeof(KEYWORD_LIST) / sizeof(KEYWORD_LIST[0]);

#endif
