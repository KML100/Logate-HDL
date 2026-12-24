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


Function(bool) ValidateCommandLineInput Open int ArgumentCount, char* Arguments[] Then
    If Not (ArgumentCount < 2 Or ArgumentCount > 2) Then Return true; End

    // for now only an argument count validation

    Print("Incorrect Input Format! Example: ./<LOGATE_EXECUTABLE_PATH> <FILE_PATH> <COMPILER_FLAGS>")

    Return false;
End

Function(int) main Open int ArgumentCount, char* Arguments[] Then
    If Not ValidateCommandLineInput(ArgumentCount, Arguments) Then Return 1; End

    Print("Compiling From ", Arguments[1], "!")

    String MainString = PreprocessFromFile(Arguments[1]);
    char* StringC = CreateStringC(MainString);

    Print(StringC)

    FreeMemory(StringC)

    /*
    
    char* FilePtr = LoadFileToBuffer(Arguments[1]);

    Print(FilePtr)

    Array TokenArray = LexicallyAnalyze(FilePtr);

    Print("Debug Token Array!")
    For ArrayOnce(Index, TokenArray) Then
        Token* IndexToken = (Token*)ReadInArray(TokenArray, Index);
        char* StringC = CreateStringC(IndexToken->TokenString);

        Print(StringC)
        FreeMemory(StringC)
    End

    FreeMemory(FilePtr)

    // Syntax Analyzis / AST Generation
    


    FreeTokenArray(TokenArray);

    // Netlist Generation


    // Blueprint Generation

    */

    Print("Compiled!")

    Return 0; 
End