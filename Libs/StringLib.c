//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: StringLib (C)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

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
Static Const size_t NULL_STRING_FALL_BACK_SIZE = 48;

#define GetStringContentPtr(Ptr) (void*)((char*)(Ptr) + STRING_INSTANCE_SIZE)

Static Function(bool) CheckForResize Open Const String Restrict StringHandle, Const long long SizeLeft, Const size_t SizeRequired Then
    If SizeLeft > (long long)SizeRequired Then Return true; End

    StringInstance* StringInstancePtr = (StringInstance*)(*StringHandle);

    size_t NewStringSize = StringInstancePtr->AllocatedSize * SCALING_FACTOR;
    StringInstancePtr = (StringInstance*)ReallocateMemory(StringInstancePtr, NewStringSize + STRING_INSTANCE_SIZE)
    If StringInstancePtr == NULL Then Return false; End

    StringInstancePtr->AllocatedSize = NewStringSize;
    StringInstancePtr->Content = GetStringContentPtr(StringInstancePtr);

    *StringHandle = StringInstancePtr;

    Return true;
End

Function(String) CreateString Open Const char* Restrict StringC, Const size_t NullInitializeSize Then

    size_t StringSizeC = NullInitializeSize;
    If NullInitializeSize <= 0 Then StringSizeC = NULL_STRING_FALL_BACK_SIZE; End
    If Not (StringC == NULL) Then StringSizeC = GetStringSizeC(StringC); End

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

    TargetStringPtr->CurrentSize = SourceStringPtr->CurrentSize;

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

Function(void) WriteInString Open Const String Restrict TargetString, Const String Restrict SourceString, Const size_t Index, Const bool OverWrite Then

    StringInstance* TargetStringPtr = (StringInstance*)(*TargetString);
    StringInstance* SourceStringPtr = (StringInstance*)(*SourceString);

    char* StartWritePtr = ((char*)TargetStringPtr->Content + Index);

    If OverWrite Then

        long long AllocatedSizeLeft = TargetStringPtr->AllocatedSize - Index;
        If Not CheckForResize(TargetString, AllocatedSizeLeft, SourceStringPtr->CurrentSize) Then Return; End

        CopyMemory(SourceStringPtr->Content, StartWritePtr, SourceStringPtr->CurrentSize)

        Return;
    End

    long long AllocatedSizeLeft = TargetStringPtr->AllocatedSize - Index - SourceStringPtr->CurrentSize;
    If Not CheckForResize(TargetString, AllocatedSizeLeft, SourceStringPtr->CurrentSize) Then Return; End

    MoveMemory(StartWritePtr, StartWritePtr + SourceStringPtr->CurrentSize, SourceStringPtr->CurrentSize - Index)
    CopyMemory(SourceStringPtr->Content, StartWritePtr, SourceStringPtr->CurrentSize)

    long long CurrentSizeDelta = TargetStringPtr->CurrentSize - Index - SourceStringPtr->CurrentSize;
    If CurrentSizeDelta > 0 Then Return; End

    TargetStringPtr->CurrentSize -= CurrentSizeDelta;

    Return;
End

Function(void) AppendInString Open Const String Restrict TargetString, Const String Restrict SourceString, Const bool ToFront Then

    If ToFront Then
        WriteInString(TargetString, SourceString, 0, false);
        Return;
    End

    StringInstance* TargetStringPtr = (StringInstance*)(*TargetString);
    WriteInString(TargetString, SourceString, TargetStringPtr->CurrentSize, false);

    Return;
End

Function(void) RemoveInString Open Const String Restrict StringHandle, Const size_t Index, Const size_t Count Then

    StringInstance* StringInstancePtr = (StringInstance*)(*StringHandle);

    MoveMemory((char*)StringInstancePtr->Content + Index + Count, (char*)StringInstancePtr->Content + Index, StringInstancePtr->CurrentSize - Index)
    SetMemory((char*)StringInstancePtr->Content + StringInstancePtr->CurrentSize - Count, 0, Count)

    StringInstancePtr->CurrentSize -= Count;

    Return;
End

Function(void) TrimInString Open Const String Restrict StringHandle, Const size_t Count, Const bool FromFront Then

    If FromFront Then RemoveInString(StringHandle, 0, Count); Return; End

    StringInstance* StringInstancePtr = (StringInstance*)(*StringHandle);
    RemoveInString(StringHandle, StringInstancePtr->CurrentSize - Count, Count);

    Return;
End

Function(String) SliceString Open Const String Restrict StringHandle, Const size_t Index Then

    StringInstance* LeftStringPtr = (StringInstance*)(*StringHandle);
    If Index > LeftStringPtr->CurrentSize Then Return CreateString(NULL, 8); End

    String RightStringSlice = CloneString(StringHandle);
    StringInstance* RightStringPtr = (StringInstance*)(*RightStringSlice);

    CopyMemory((char*)LeftStringPtr->Content + Index, RightStringPtr->Content, LeftStringPtr->CurrentSize - Index)

    TrimInString(StringHandle, LeftStringPtr->CurrentSize - Index, false);

    Return RightStringSlice;
End
