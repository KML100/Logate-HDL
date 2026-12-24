//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: LexicalAnalyzer (Header)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#ifndef LEXICAL_ANALYZER_H
#define LEXICAL_ANALYZER_H

#include "../Includes/SyntaxLib.h"
#include "../Includes/ArrayLib.h"

#include "../CompilerData/TokenData.h"

Define Struct
    String TokenString;
    TOKEN_ENUM TokenEnum;
As Token Set

Function(Array) LexicallyAnalyze Open char* BufferPtr Close
Function(void) FreeTokenArray Open Array TokenArray Close

#endif
