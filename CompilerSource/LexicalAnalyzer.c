//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: LexicalAnalyzer (C)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "../Includes/SyntaxLib.h"
#include "../Includes/PrintLib.h"
#include "../Includes/MemoryLib.h"
#include "../Includes/ArrayLib.h"
#include "../Includes/StringLib.h"

#include "../CompilerData/TokenData.h"
#include "../CompilerData/CharacterData.h"

Define Struct
    String TokenString;
    TOKEN_ENUM TokenEnum;
As Token Set

Static Function(TokenListEntry) GetToken Open Const char* Restrict TokenStart, Const size_t TokenLength Then
    For size_t Index = 0 To Index < TOKEN_COUNT To Index++ Then
        TokenListEntry Token = TOKEN_LIST[Index];

        If Not (Token.Length == TokenLength) Then Continue End

        int FoundToken = CompareMemory(TokenStart, Token.Text, Token.Length)
        If Not (FoundToken == 0) Then Continue End

        Return Token;
    End

    Return DESCRIPTOR_ENTRY;
End

Static Function(CHARACTER_CLASS) GetClass Open Const char Character Then
    Return CHARACTER_CLASS_TABLE[(uint8_t)Character];
End

Static Function(void) AppendToken Open Const Array Restrict TokenArray, const char* StringC, Const TOKEN_ENUM TokenEnum Then
    Token NewToken = {.TokenString = CreateString(StringC, 0), .TokenEnum = TokenEnum}; 
    AppendInArray(TokenArray, &NewToken);
    Return;
End

Static Function(void) HandleExpression Open Const Array Restrict TokenArray, char** BuferPtrPtr Then

    char* BufferPtr = *BuferPtrPtr;
    char* TokenStart = BufferPtr;
    While GetClass(*BufferPtr) == LETTER Or GetClass(*BufferPtr) == NUMBER Then (*BuferPtrPtr)++; BufferPtr++; End

    size_t TokenLength = BufferPtr - TokenStart;
    TokenListEntry GotToken = GetToken(TokenStart, TokenLength);

    If Not (GotToken.Type == DESCRIPTOR) Then
        AppendToken(TokenArray, GotToken.Text, GotToken.Type);
        Return; 
    End

    char SavedCharacter = *(TokenStart + TokenLength);
    *(TokenStart + TokenLength) = '\0';

    AppendToken(TokenArray, TokenStart, DESCRIPTOR);

    *(TokenStart + TokenLength) = SavedCharacter;
    
    Return;
End

Function(Array) LexicallyAnalyze Open char* BufferPtr Then

    Array TokenArray = CreateArray(1028, sizeof(Token), false);

    While Not (*BufferPtr == '\0') Then

        bool Increment = true;
        Switch GetClass(*BufferPtr) Then
            Case(OPEN_PARENTHESIS)
                AppendToken(TokenArray, "(", SINGLE); Break
            Case(CLOSE_PARENTHESIS)
                AppendToken(TokenArray, ")", SINGLE); Break
            Case(OPEN_BRACKET)
                AppendToken(TokenArray, "[", SINGLE); Break
            Case(CLOSE_BRACKET)
                AppendToken(TokenArray, "]", SINGLE); Break
            Case(COMMA)
                AppendToken(TokenArray, ",", SINGLE); Break
            Case(LETTER) 
                HandleExpression(TokenArray, &BufferPtr); Increment = false; Break
            Case(NUMBER) 
                HandleExpression(TokenArray, &BufferPtr); Increment = false; Break
            Case(INVALID) 
                Break
            Default 
                Break
        End

        If Increment Then BufferPtr++; End
    End

    Return TokenArray;
End

Function(void) FreeTokenArray Open Array TokenArray Then
    For ArrayOnce(Index, TokenArray) Then
        Token* IndexToken = (Token*)ReadInArray(TokenArray, Index);
        FreeString(IndexToken->TokenString);
    End
End