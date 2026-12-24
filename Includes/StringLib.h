//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: StringLib (Header)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#ifndef STRINGLIB_H
#define STRINGLIB_H

#include "../Includes/SyntaxLib.h"
#include "../Includes/ArrayLib.h"

Define void** String;

Function(String) CreateString Open Const char* Restrict StringC, Const size_t NullInitializeSize Close
Function(char*) CreateStringC Open Const String Restrict StringHandle Close
Function(void) FreeString Open String Restrict StringHandle Close
Function(String) CloneString Open Const String Restrict StringHandle Close
Function(void) ClearString Open String Restrict StringHandle Close

Function(void) WriteInString Open Const String Restrict TargetString, Const String Restrict SourceString, Const size_t Index, Const bool OverWrite Close
Function(void) AppendInString Open Const String Restrict TargetString, Const String Restrict SourceString, Const bool ToFront Close
Function(void) AppendInStringAsStringC Open Const String Restrict TargetString, Const char* Restrict StringC, Const size_t Count Close

Function(void) RemoveInString Open Const String Restrict StringHandle, Const size_t Index, Const size_t Count Close
Function(void) TrimInString Open Const String Restrict StringHandle, Const size_t Count, Const bool FromFront Close
Function(String) SliceString Open Const String Restrict StringHandle, Const size_t Index Close

Function(bool) StringEquals Open Const String StringHandleA, Const String StringHandleB Close
Function(Array) FindSubStrings Open Const String SourceString, Const String SubString Close
Function(char*) StringContentAt Open Const String StringHandle, Const size_t Index Close
Function(size_t) GetStringSize Open Const String StringHandle Close

#endif
