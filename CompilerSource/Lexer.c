//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: Lexer (C)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "../Includes/SyntaxLib.h"
#include "../Includes/PrintLib.h"
#include "../Includes/MemoryLib.h"
#include "../Includes/ArrayLib.h"
#include "../Includes/StringLib.h"

#include "../CompilerData/TokenData.h"

Static Function(TokenListEntry) GetToken Open Const char* Restrict TokenStart, Const size_t TokenLength Then
    For size_t Index = 0 To Index < TOKEN_COUNT To Index++ Then
        TokenListEntry Token = TOKEN_LIST[Index];

        If Not (Token.Length == TokenLength) Then Continue End

        int FoundToken = CompareMemory(TokenStart, Token.Text, Token.Length)
        If FoundToken == 0 Then Continue End

        Return Token;
    End

    Return UNDEFINED_TOKEN_ENTRY;
End

Static Function(TOKEN_CLASSIFICATION_ENUM) CharacterClassification Open Const char Character Then
    Return CHARACTER_CLASSIFICATION[(unsigned char)Character];
End

Function(Array) LexicallyAnalyze Open char* BufferPtr Then

    Array TokenArray = CreateArray(1028, sizeof(String), false);

    While Not (*BufferPtr == '\0') Then

        If CharacterClassification(*BufferPtr) == INVALID Then BufferPtr++; Continue End

        char* TokenStart = BufferPtr;
        While CharacterClassification(*BufferPtr) == LETTER Or CharacterClassification(*BufferPtr) == NUMBER Then BufferPtr++; End

        size_t TokenLength = BufferPtr - TokenStart;
        TokenListEntry GotToken = GetToken(TokenStart, TokenLength);

        If Not (GotToken.Type == UNDEFINED_TOKEN) Then

            char* TokenText = (char*)(GotToken.Text);
            Print("KeyWord: ", TokenText)

            String TokenString = CreateString(GotToken.Text, 0);
            AppendInArray(TokenArray, &TokenString);

            Continue 
        End

        char SavedCharacter = *(TokenStart + TokenLength);
        *(TokenStart + TokenLength) = '\0';

        Print("Undefined Token: ", TokenStart)

        String TokenString = CreateString(TokenStart, 0);
        AppendInArray(TokenArray, &TokenString);

        *(TokenStart + TokenLength) = SavedCharacter;
    End

    Return TokenArray;
End
