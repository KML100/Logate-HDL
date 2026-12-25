//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: SyntaxAnalyzer (C)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "../Includes/SyntaxLib.h"
#include "../Includes/PrintLib.h"
#include "../Includes/MemoryLib.h"
#include "../Includes/ArrayLib.h"
#include "../Includes/StringLib.h"

#include "../CompilerData/TokenData.h"
#include "../CompilerData/SyntaxData.h"


// WAITING FOR HASHMAP IMPLEMENTATION.

// use hashmaps in the generic AST node struct to get key-value pairs, string to child node ptr, thus making a generic struct that can be adapted for nearly all use cases.


Static Function(AstNode*) NewNode Open Const Array Restrict AST, AstNode** restrict LastNodeHandle Then

    AllocateMemory(AllocationPtr, sizeof(AstNode))

    AstNode* NewAstNode = (AstNode*)AllocationPtr;
    NewAstNode->ParentNode = *LastNodeHandle;
    NewAstNode->ChildNodes = CreateArray(4*sizeof(intptr_t), sizeof(intptr_t), true);

    *LastNodeHandle = NewAstNode;

    AppendInArray(AST, &NewAstNode);

    Return NewAstNode;
End

Static Function(AstNode*) BackTrackAST Open AstNode** restrict LastNodeHandle Then

End

Function(Array) SyntacticallyAnalyze Open Const Array Restrict TokenArray Then

    Array AST = CreateArray(1048, sizeof(AstNode), true);

    size_t TokenArrayLength = GetLengthArray(TokenArray);
    size_t TokenIndex = 0;

    AstNode* LastNode = NULL;
    AstNode** LastNodeHandle = &LastNode;
    While TokenIndex < TokenArrayLength Then
        Token CurrentToken = *(Token*)ReadInArray(TokenArray, TokenIndex);

        Switch CurrentToken.TokenEnum Then
            Case(TOKEN_MODULE)

                AstNode* ModuleNode = NewNode(AST, LastNodeHandle);



                Break
            Case(TOKEN_RETURN)

                Break  
            Case(TOKEN_END)

                Break
            Case(TOKEN_WIRE)

                Break        
            Default Break
        End
        
        TokenIndex++;
    End

    Return AST;
End

Function(void) FreeAST Open Const Array Restrict AST Then

End
