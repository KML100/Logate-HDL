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
Static Const size_t STRING_INSTANCE_SIZE = sizeof(StringInstance);

#define GetStringContentPtr(Ptr) (void*)((char*)(Ptr) + STRING_INSTANCE_SIZE)

Function(String) CreateString Open Const char* Restrict StringC, Const size_t NullInitializeSize Then

    size_t StringSizeC = NullInitializeSize;
    If Not (StringC == NULL) Then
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

Function(char*) NewStringC Open Const String Restrict StringHandle Then

    StringInstance* StringInstancePtr = (StringInstance*)(*StringHandle);
    AllocateMemory(AllocationPtr, StringInstancePtr->CurrentSize + 1)

    char* NewStringC = (char*)(AllocationPtr);
    CopyMemory(StringInstancePtr->Content, NewStringC, StringInstancePtr->CurrentSize)

    NewStringC[StringInstancePtr->CurrentSize] = '\0';

    Return NewStringC;
End

Function(void) ClearString Open String Restrict StringHandle Then

    StringInstance* StringInstancePtr = (StringInstance*)(*StringHandle);
    SetMemory(StringInstancePtr->Content, 0, StringInstancePtr->CurrentSize)

    StringInstancePtr->CurrentSize = 0;

    Return;
End

Function(String) CloneString Open Const String Restrict StringHandle Then

    StringInstance* SourceStringPtr = (StringInstance*)(*StringHandle);

    String NewString = CreateString(NULL, SourceStringPtr->AllocatedSize);
    StringInstance* TargetStringPtr = (StringInstance*)(*NewString);

    CopyMemory(SourceStringPtr->Content, TargetStringPtr->Content, SourceStringPtr->CurrentSize)

    Return NewString;
End

Function(bool) StringEquals Open Const String StringHandleA, Const String StringHandleB Then

    StringInstance* StringPtrA = (StringInstance*)(*StringHandleA);
    StringInstance* StringPtrB = (StringInstance*)(*StringHandleB);

    If Not (StringPtrA->CurrentSize == StringPtrB->CurrentSize) Then Return false; End 
    
    char* StringContentA = StringPtrA->Content;
    char* StringContentB = StringPtrB->Content;
    For size_t Index = 0 To Index < StringPtrA->CurrentSize To Index++ Then
        If StringContentA[Index] == StringContentB[Index] Then Continue End
        Return false;
    End

    Return true;
End
