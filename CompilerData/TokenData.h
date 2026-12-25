//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: TokenData (Header)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#ifndef TOKEN_DATA_H
#define TOKEN_DATA_H

#include "../Includes/SyntaxLib.h"
#include "../Includes/StringLib.h"

Define Enums
    TOKEN_MODULE,
    TOKEN_END,
    TOKEN_RETURN,
    TOKEN_WIRE,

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
    { .Text = "End", .Length = strlen("End"), .Type = TOKEN_END },
    { .Text = "Return", .Length = strlen("Return"), .Type = TOKEN_RETURN },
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

Define Struct
    String TokenString;
    TOKEN_ENUM TokenEnum;
As Token Set

#endif
