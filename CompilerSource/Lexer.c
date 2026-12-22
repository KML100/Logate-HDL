//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: Lexer (C)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "Includes/SyntaxLib.h"
#include "Includes/PrintLib.h"
#include "Includes/ArrayLib.h"
#include "Includes/StringLib.h"

#include "../CompilerData/KeywordList.h"

Static Function(TokenEnum) GetToken Open Const char* Restrict TokenStart, Const size_t TokenLength Then

End

Static Function(bool) IsInvalidCharacter Open Const char Character Then
    If Character == '\n' Or Character == '\t' Or Character == '\r' Or Character == '\v' Or Character == ' ' Then Return true; End
    Return false;
End

Static Function(bool) IsValidCharacter Open Const char Character Then

    

    Return false;
End

Function(Array) LexicallyAnalyze Open char* BufferPtr Then

    Array TokenArray = CreateArray(1028, sizeof(TokenEnum), false);

    While Not (*BufferPtr == '\0') Then
        If IsInvalidCharacter(*BufferPtr) Then Continue End
        
        char* TokenStart = BufferPtr;
        While IsValidCharacter(*BufferPtr) Then BufferPtr++; End
        size_t TokenLength = TokenStart - BufferPtr;

        TokenEnum GotToken = GetToken(TokenStart, TokenLength);
        AppendInArray(TokenArray, &GotToken);

        BufferPtr++;
    End
    
    Return TokenArray;
End
