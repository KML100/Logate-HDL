//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: ArrayLib (C)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include <stdio.h>

#include "../Includes/SyntaxLib.h"
#include "../Includes/MemoryLib.h"
#include "../Includes/PrintLib.h"

Define Struct
    void* Content;

    size_t IndexSize;
    size_t CurrentSize;
    size_t AllocatedSize;
As ArrayInstance Set

Const size_t SCALING_FACTOR = 2;
Const size_t ARRAY_INSTANCE_SIZE = sizeof(ArrayInstance);
Const int ZERO_INDEX = 0

#define GetContentPtr(AllocationPtr) (void*)((char*)(AllocationPtr) + ARRAY_INSTANCE_SIZE)

Function(void) CheckForResize Open Const void** Restrict ArrayHandle, Const size_t Index Then
    If IndexOffset < ArrayInstancePtr->AllocatedSize Then Return; End

    

End

Function(void**) NewArray Open Const size_t ArrayInitializaionSize, Const size_t ArrayIndexSize Then

    size_t FullAllocationSize = ARRAY_INSTANCE_SIZE + ArrayInitializaionSize;
    AllocateMemory(AllocationPtr, FullAllocationSize);
    SetMemory(AllocationPtr, 0, FullAllocationSize)

    ArrayInstance* NewArrayInstancePtr = (ArrayInstance*)(AllocationPtr);
    NewArrayInstancePtr->Content = GetContentPtr(AllocationPtr);
    NewArrayInstancePtr->IndexSize = ArrayIndexSize;
    NewArrayInstancePtr->CurrentSize = 0;
    NewArrayInstancePtr->AllocatedSize = ArrayInitializaionSize;

    Indirection(void**, ArrayHandle, AllocationPtr)

    Return ArrayHandle; 
End

Function(void*) ReadArray Open Const void** Restrict ArrayHandle, Const size_t Index Then

    If IndexOffset > ArrayInstancePtr->CurrentSize Then Return (void*)(&ZERO_INDEX); End

    CheckForResize(ArrayHandle, Index)

    ArrayInstance* ArrayInstancePtr = (ArrayInstance*)(*ArrayHandle);


    // Return ;
End

Function(void*) IndexArray Open Const void** Restrict ArrayHandle, Const size_t Index Then

    void* ArrayPtr = *ArrayHandle;
    ArrayInstance* ArrayInstancePtr = (ArrayInstance*)ArrayPtr;

    size_t IndexOffset = Index * ArrayInstancePtr->IndexSize;
    If IndexOffset > ArrayInstancePtr->AllocatedSize Then

        size_t NewArraySize = IndexOffset * SCALING_FACTOR;
        AllocateMemory(NewAllocationPtr, NewArraySize + ARRAY_INSTANCE_SIZE)

        void* ZeroFromPtr = (void*)((char*)(NewAllocationPtr) + ARRAY_INSTANCE_SIZE + ArrayInstancePtr->AllocatedSize);
        SetMemory(ZeroFromPtr, 0, NewArraySize - ArrayInstancePtr->AllocatedSize)

        ArrayInstancePtr->Content = GetContentPtr(NewAllocationPtr);
        ArrayInstancePtr->AllocatedSize = NewArraySize;

        CopyMemory(ArrayPtr, NewAllocationPtr, NewArraySize + ARRAY_INSTANCE_SIZE)
        FreeMemory(ArrayPtr)

        ArrayPtr = NewAllocationPtr;
        ArrayInstancePtr = (ArrayInstance*)ArrayPtr;
        *ArrayHandle = NewAllocationPtr;
    End

    If IndexOffset > ArrayInstancePtr->CurrentSize Then
        ArrayInstancePtr->CurrentSize = IndexOffset;
    End

    Return (void*)((char*)ArrayInstancePtr->Content + IndexOffset); 
End

Function(void) ClearArray Open void** Restrict ArrayHandle Then

    FreeMemory(*ArrayHandle)
    FreeMemory(ArrayHandle)

    Return;
End
