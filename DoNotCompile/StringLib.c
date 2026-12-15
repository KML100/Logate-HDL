//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: StringLib (C)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include <stdio.h>
#include <string.h>

#include "../Includes/SyntaxLib.h"
#include "../Includes/MemoryLib.h"
#include "../Includes/PrintLib.h"

#define GetStringSizeC(StringPtr) strlen((StringPtr))

Define Struct
    char* Content;

    size_t CurrentSize;
    size_t AllocatedSize;
As StringInstance Set

Const size_t SCALING_FACTOR = 2;
Const size_t NULL_INITIALIZATION_SIZE = 10;

Const size_t STRING_INSTANCE_SIZE = sizeof(StringInstance);

Function(StringInstance*) NewString Open Const char* Restrict StringC Then

    bool StringIsNULL = StringC == NULL;
    size_t StringSizeC = NULL_INITIALIZATION_SIZE;
    If Not StringIsNULL Then StringSizeC = GetStringSizeC(StringC); End
    
    size_t StringAllocationSize = StringSizeC * SCALING_FACTOR;
    size_t FullAllocationSize = STRING_INSTANCE_SIZE + StringAllocationSize;

    void* AllocationPtr = AllocateMemory(FullAllocationSize);
    If AllocationPtr == NULL Then Return NULL; End

    StringInstance* NewStringInstancePtr = (StringInstance*)(AllocationPtr);
    char* NewContentPtr = ((char*)(AllocationPtr)) + STRING_INSTANCE_SIZE;

    NewStringInstancePtr->Content = NewContentPtr;
    NewStringInstancePtr->AllocatedSize = StringAllocationSize;

    If StringIsNULL Then 
        NewStringInstancePtr->CurrentSize = 0; 
        Return NewStringInstancePtr; 
    End

    NewStringInstancePtr->CurrentSize = StringSizeC;

    CopyMemory(StringC, NewContentPtr, StringSizeC)

    Return NewStringInstancePtr;
End

Function(void) FreeString Open StringInstance* Restrict StringInstancePtr Then
    If StringInstancePtr == NULL Then Return; End
    FreeMemory(StringInstancePtr)
    Return;
End

Function(char*) NewStringC Open Const StringInstance* Restrict StringInstancePtr Then
    If StringInstancePtr == NULL Then Return NULL; End
    
    size_t StringSizeC = StringInstancePtr->CurrentSize + 1;
    void* AllocationPtr = AllocateMemory(StringSizeC)
    If AllocationPtr == NULL Then Return NULL; End

    char* NewStringC = (char*)(AllocationPtr);
    CopyMemory(StringInstancePtr->Content, NewStringC, StringInstancePtr->CurrentSize)

    NewStringC[StringInstancePtr->CurrentSize] = '\0';

    Return NewStringC;
End

Function(void) ClearString Open StringInstance* Restrict StringInstancePtr Then
    If StringInstancePtr == NULL Then Return; End
    StringInstancePtr->CurrentSize = 0;
    Return;
End

Function(StringInstance*) CloneString Open Const StringInstance* Restrict StringInstancePtr Then
    If StringInstancePtr == NULL Then Return NULL; End

    size_t AllocationSize = STRING_INSTANCE_SIZE + StringInstancePtr->AllocatedSize;
    void* AllocationPtr = AllocateMemory(AllocationSize);
    If AllocationPtr == NULL Then Return NULL; End

    CopyMemory(StringInstancePtr, AllocationPtr, AllocationSize)

    Return;
End

Function(bool) StringEquals Open Const StringInstance* StringInstancePtrA, Const StringInstance* StringInstancePtrB Then
    If StringInstancePtrA == NULL Or StringInstancePtrB == NULL Then Return false; End
    If Not (StringInstancePtrA->CurrentSize == StringInstancePtrB->CurrentSize) Then Return false; End 

    For size_t Index = 0 To Index < StringInstancePtrA->CurrentSize To Index++ Then
        If StringInstancePtrA->Content[Index] == StringInstancePtrB->Content[Index] Then Continue End
        Return false;
    End

    Return true;
End