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
    char* Content;

    size_t CurrentSize;
    size_t AllocatedSize;
As StringInstance Set

Define void** String;

Static Const size_t SCALING_FACTOR = 2;
Static Const size_t NULL_INITIALIZATION_SIZE = 10;
Static Const size_t STRING_INSTANCE_SIZE = sizeof(StringInstance);

// Function(String) NewString Open Const char* Restrict StringC Then

// End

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