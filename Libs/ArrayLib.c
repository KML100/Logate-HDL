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
    bool Unsorted;
    size_t IndexSize;
    size_t CurrentSize;
    size_t AllocatedSize;
As ArrayInstance Set

Define void** Array;

Static Const size_t SCALING_FACTOR = 2;
Static Const size_t ARRAY_INSTANCE_SIZE = sizeof(ArrayInstance);
Static Const size_t ZERO_INDEX = 0;

#define GetContentPtr(Ptr) (void*)((char*)(Ptr) + ARRAY_INSTANCE_SIZE)

Function(bool) CheckForResize Open Const Array Restrict ArrayHandle, Const size_t Index Then

    ArrayInstance* ArrayInstancePtr = (ArrayInstance*)(*ArrayHandle);
    size_t IndexOffset = Index * ArrayInstancePtr->IndexSize;

    If IndexOffset + ArrayInstancePtr->IndexSize <= ArrayInstancePtr->AllocatedSize Then Return true; End
    If IndexOffset == 0 Then IndexOffset = ArrayInstancePtr->IndexSize; End
    
    size_t NewArraySize = IndexOffset * SCALING_FACTOR;
    ArrayInstancePtr = (ArrayInstance*)ReallocateMemory(ArrayInstancePtr, NewArraySize + ARRAY_INSTANCE_SIZE)
    If ArrayInstancePtr == NULL Then Return false; End

    ArrayInstancePtr->AllocatedSize = NewArraySize;
    ArrayInstancePtr->Content = GetContentPtr(ArrayInstancePtr);

    *ArrayHandle = ArrayInstancePtr;

    Return true;
End

Function(Array) NewArray Open Const size_t ArrayInitializaionSize, Const size_t ArrayIndexSize, bool Unsorted Then

    size_t FullAllocationSize = ARRAY_INSTANCE_SIZE + ArrayInitializaionSize;
    AllocateMemory(AllocationPtr, FullAllocationSize);
    SetMemory(AllocationPtr, 0, FullAllocationSize)

    ArrayInstance* NewArrayInstancePtr = (ArrayInstance*)(AllocationPtr);
    NewArrayInstancePtr->Content = GetContentPtr(AllocationPtr);
    NewArrayInstancePtr->IndexSize = ArrayIndexSize;
    NewArrayInstancePtr->Unsorted = Unsorted;
    NewArrayInstancePtr->CurrentSize = 0;
    NewArrayInstancePtr->AllocatedSize = ArrayInitializaionSize;

    Indirection(Array, ArrayHandle, AllocationPtr)

    Return ArrayHandle; 
End

Function(void*) ReadInArray Open Const Array Restrict ArrayHandle, Const size_t Index Then

    ArrayInstance* ArrayInstancePtr = (ArrayInstance*)(*ArrayHandle);
    size_t IndexOffset = Index * ArrayInstancePtr->IndexSize;
    If IndexOffset >= ArrayInstancePtr->CurrentSize Then Return (void*)(&ZERO_INDEX); End

    ArrayInstancePtr = (ArrayInstance*)(*ArrayHandle);

    Return (void*)((char*)(ArrayInstancePtr->Content) + IndexOffset);
End

Function(void) WriteInArray Open Const Array Restrict ArrayHandle, Const size_t Index, Const void* Value Then

    If Not CheckForResize(ArrayHandle, Index) Then Return; End

    ArrayInstance* ArrayInstancePtr = (ArrayInstance*)(*ArrayHandle);
    size_t IndexOffset = Index * ArrayInstancePtr->IndexSize;

    CopyMemory(Value, (char*)ArrayInstancePtr->Content + IndexOffset, ArrayInstancePtr->IndexSize)

    If IndexOffset < ArrayInstancePtr->CurrentSize Then Return; End

    ArrayInstancePtr->CurrentSize = IndexOffset;

    Return;
End

Inline Function(void) AppendInArray Open Const Array Restrict ArrayHandle, Const void* Value Then

    ArrayInstance* ArrayInstancePtr = (ArrayInstance*)(*ArrayHandle);

    WriteInArray(ArrayHandle, ArrayInstancePtr->CurrentSize / ArrayInstancePtr->IndexSize, Value);

    Return;
End

Function(void) RemoveInArray Open Const Array Restrict ArrayHandle, Const size_t Index Then

    ArrayInstance* ArrayInstancePtr = (ArrayInstance*)(*ArrayHandle);
    size_t IndexOffset = Index * ArrayInstancePtr->IndexSize;

    If ArrayInstancePtr->CurrentSize < IndexOffset Then Return; End
    
    If IndexOffset == 0 And ArrayInstancePtr->CurrentSize == ArrayInstancePtr->IndexSize Then ArrayInstancePtr->CurrentSize = 0; Return; End 

    If ArrayInstancePtr->Unsorted Then

        CopyMemory((char*)ArrayInstancePtr->Content + ArrayInstancePtr->CurrentSize - ArrayInstancePtr->IndexSize, (char*)ArrayInstancePtr->Content + IndexOffset, ArrayInstancePtr->IndexSize)
        ArrayInstancePtr->CurrentSize -= ArrayInstancePtr->IndexSize;

        Return;
    End

    MoveMemory((char*)ArrayInstancePtr->Content + IndexOffset + ArrayInstancePtr->IndexSize, (char*)ArrayInstancePtr->Content + IndexOffset, ArrayInstancePtr->CurrentSize - IndexOffset - ArrayInstancePtr->IndexSize)
    ArrayInstancePtr->CurrentSize -= ArrayInstancePtr->IndexSize;

    Return;
End

// Function(void) ClearArray Open Const Array Restrict ArrayHandle Then

// End

Inline Function(void) FreeArray Open Array Restrict ArrayHandle Then

    FreeMemory(*ArrayHandle)
    FreeMemory(ArrayHandle)

    Return;
End
