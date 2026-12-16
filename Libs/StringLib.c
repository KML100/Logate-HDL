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
    void* Content;
    size_t CurrentSize;
    size_t AllocatedSize;
As StringInstance Set

Define void** String;

Static Const size_t SCALING_FACTOR = 2;
Static Const size_t NULL_INITIALIZATION_SIZE = 10;
Static Const size_t STRING_INSTANCE_SIZE = sizeof(StringInstance);

#define GetStringContentPtr(Ptr) (void*)((char*)(Ptr) + STRING_INSTANCE_SIZE)

Function(String) NewString Open Const char* Restrict StringC Then

    size_t StringSizeC;
    If StringC == NULL Then
        StringSizeC = NULL_INITIALIZATION_SIZE;
    Else
        StringSizeC = GetStringSizeC(StringC);
    End

    size_t AllocationSize = StringSizeC + STRING_INSTANCE_SIZE; 
    AllocateMemory(NewAllocation, AllocationSize)

    StringInstance* StringInstancePtr = (StringInstance*)NewAllocation;
    StringInstancePtr->Content = GetStringContentPtr(StringInstancePtr);
    StringInstancePtr->CurrentSize = 0;
    StringInstancePtr->AllocatedSize = StringSizeC;

    If Not (StringC == NULL) Then
        StringInstancePtr->CurrentSize = StringSizeC;
        CopyMemory(StringC, (char*)StringInstancePtr->Content, StringSizeC)
    End

    Indirection(String, StringHandle, NewAllocation)

    Return StringHandle;
End

Function(void) FreeString Open String Restrict StringHandle Then
    FreeMemory(*StringHandle)
    FreeMemory(StringHandle)
    Return;
End

// Function(char*) NewStringC Open Const String Restrict StringHandle Then

// End

// Function(void) ClearString Open String Restrict StringHandle Then

// End

// Function(String) CloneString Open Const String Restrict StringHandle Then

// End

// Function(bool) StringEquals Open Const String StringHandleA, Const String StringHandleB Then

// End


// Function(void) FreeString Open String Restrict StringHandle Then

// End