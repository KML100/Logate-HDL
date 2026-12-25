//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: LogateMain (C)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "Includes/SyntaxLib.h"
#include "Includes/PrintLib.h"
#include "Includes/MemoryLib.h"
#include "Includes/ArrayLib.h"
#include "Includes/StringLib.h"

#include "CompilerIncludes/Preprocessor.h"
#include "CompilerIncludes/LexicalAnalyzer.h"
#include "CompilerIncludes/SyntaxAnalyzer.h"

Function(bool) ValidateCommandLineInput Open int ArgumentCount, char* Arguments[] Then
    If Not (ArgumentCount < 2 Or ArgumentCount > 2) Then Return true; End

    // for now only an argument count validation

    Print("Incorrect Input Format! Example: ./<LOGATE_EXECUTABLE_PATH> <FILE_PATH> <COMPILER_FLAGS>")

    Return false;
End

Function(int) main Open int ArgumentCount, char* Arguments[] Then
    If Not ValidateCommandLineInput(ArgumentCount, Arguments) Then Return 1; End

    Print("Compiling From ", Arguments[1])

    // Preprocessing / Dependency Resolving

    String MainString = PreprocessFromFile(Arguments[1]);
    char* MainStringC = CreateStringC(MainString);

    // Lexical Analyzis

    Array TokenArray = LexicallyAnalyze(MainStringC);

    Print("Debug Token Array!")
    For ArrayOnce(Index, TokenArray) Then
        Token* IndexToken = (Token*)ReadInArray(TokenArray, Index);
        char* StringC = CreateStringC(IndexToken->TokenString);

        Print(StringC)
        FreeMemory(StringC)
    End

    FreeMemory(MainStringC)

    // Syntax Analyzis / AST Generation
    
    Array AST = SyntacticallyAnalyze(TokenArray);

    FreeTokenArray(TokenArray);

    // Netlist Generation

    
    
    FreeAST(AST);

    // Blueprint Generation



    Print("Compiled!")

    Return 0; 
End