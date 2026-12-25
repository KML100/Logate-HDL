//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: HashMap (C)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "../Includes/SyntaxLib.h"
#include "../Includes/MemoryLib.h"
#include "../Includes/PrintLib.h"

Define Struct

As HashMapInstance Set

Define void** HashMap;

Static Const uint64_t FNV_OFFSET_BASIS = 14695981039346656037ULL;
Static Const uint64_t FNV_PRIME = 1099511628211ULL;

Static Function(uint64_t) HashStringC Open Const char* Restrict StringC, Const size_t Length Then

    uint64_t Hash = FNV_OFFSET_BASIS;

    For size_t Index = 0 To Index < Length To Index++ Then
        Hash ^= (uint64_t)(uint8_t)StringC[Index];
        Hash *= FNV_PRIME;
    End

    Return Hash;
End

Static Function(size_t) FindFreeIndex Open Const char* Restrict StringC, Const size_t Length Then

    // size_t Index = (size_t)(Hash % Capacity);

    // if index not free then linear search through the hashmap 

End

Function(HashMap) CreateHashMap Open void Then


    // Indirection(Array, ArrayHandle, AllocationPtr)

    // Return ArrayHandle; 
End

Function(void*) IndexHashMap Open void Then

End

Function(void*) IndexHashMapStrinC Open void Then

End

