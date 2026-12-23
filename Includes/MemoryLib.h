//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: MemoryLib (Header)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#ifndef MEMORYL_LIB
#define MEMORYL_LIB

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define AllocateMemory(Name, ByteSize) void*(Name) = malloc((ByteSize)); if ((Name) == NULL){ Return NULL; };
#define UnsafeAllocateMemory(ByteSize) malloc((ByteSize));

#define ChunkAllocateMemory(Count, ByteSize) calloc((Count), (ByteSize));
#define ReallocateMemory(MemoryPtr, ByteSize) realloc((MemoryPtr), (ByteSize)); 
#define FreeMemory(MemoryPtr) if (MemoryPtr != NULL) {free((MemoryPtr)); (MemoryPtr) = NULL;}

#define CopyMemory(SourcePtr, TargetPtr, ByteCount) memcpy((TargetPtr), (SourcePtr), (ByteCount));
#define MoveMemory(SourcePtr, TargetPtr, ByteCount) memmove((TargetPtr), (SourcePtr), (ByteCount));
#define SetMemory(Destination, Value, ByteCount) memset((Destination), (Value), (ByteCount));
#define CompareMemory(BufferA, BufferB, ByteCount) memcmp((BufferA), (BufferB), (ByteCount));

#define Indirection(Type, Name, ToPtr) Type(Name) = malloc(sizeof(intptr_t)); if ((Name) == NULL){ FreeMemory(ToPtr); Return NULL; }; *(Name) = (ToPtr);

#endif
