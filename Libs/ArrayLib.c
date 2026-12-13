//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: ArrayLib (C)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include <stdio.h>
#include <string.h>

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

Function(void**) NewArray Open Const size_t ArrayInitializaionSize, Const size_t ArrayIndexSize Then

    size_t FullAllocationSize = ARRAY_INSTANCE_SIZE + ArrayInitializaionSize;
    void* AllocationPtr = AllocateMemory(FullAllocationSize);
    If AllocationPtr == NULL Then Return NULL; End

    ArrayInstance* NewArrayInstancePtr = (ArrayInstance*)(AllocationPtr);
    NewArrayInstancePtr->Content = (void*)((char*)(AllocationPtr) + ARRAY_INSTANCE_SIZE);
    NewArrayInstancePtr->IndexSize = ArrayIndexSize;
    NewArrayInstancePtr->CurrentSize = 0;
    NewArrayInstancePtr->AllocatedSize = 0;

    //Return (void*)NewArrayInstancePtr; // needs to return a void**
End

Function(void*) Index Open Const void** Restrict ArrayPtr, Const size_t Index Then

    ArrayInstance* ArrayInstancePtr = (ArrayInstance*)ArrayPtr;

    size_t IndexOffset = Index * ArrayInstancePtr->IndexSize;
    If IndexOffset > ArrayInstancePtr->AllocatedSize Then

        size_t NewArraySize = IndexOffset * SCALING_FACTOR;
        void* NewAllocation = ReallocateMemory(ArrayPtr, NewArraySize)
        //ArrayPtr* = NewAllocation; // smth wrong with this
    End

     
End