//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: ArrayLib (Header)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#ifndef ARRAYLIB_H
#define ARRAYLIB_H

#include "SyntaxLib.h"

Define void** Array;

Function(Array) CreateArray Open Const size_t ArrayInitializaionSize, Const size_t ArrayIndexSize, bool Unsorted Close
Function(void) ClearArray Open Const Array Restrict ArrayHandle Close
Function(void) FreeArray Open Array Restrict ArrayHandle Close

Function(const void const*) ReadInArray Open Const Array Restrict ArrayHandle, Const size_t Index Close
Function(void) WriteInArray Open Const Array Restrict ArrayHandle, Const size_t Index, Const void* Value Close
Function(void) AppendInArray Open Const Array Restrict ArrayHandle, Const void* Value Close
Function(void) RemoveInArray Open Const Array Restrict ArrayHandle, Const size_t Index Close

Function(size_t) GetLengthArray Open Const Array Restrict ArrayHandle Close

#define ArrayOnce(IndexName, ArrayHandle) size_t (IndexName) = 0 ; (IndexName) < GetLengthArray((ArrayHandle)) ; (IndexName)++

#endif
