//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: StringLib (Header)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#ifndef STRINGLIB_H
#define STRINGLIB_H

#include <stdbool.h>
#include <stdio.h>

struct String {
    char* ContentPtr;

    size_t Length;
    size_t AllocatedLength;
};

struct ConvertedStringC{
    char* String;
    size_t Length;
};

struct String* CreateString(const char* restrict StringC);
void ClearString(struct String** restrict StringPtr);

struct ConvertedStringC* ConvertFromString(const struct String* restrict String);
void ClearConvertedStringC(struct ConvertedStringC** restrict StringPtrC);

//void AppendToString(struct String* TargetString, const int Position, const struct String* InputString, const bool FreeInputAfter);
void WriteToString(struct String* TargetString, const size_t ToIndex, const struct String* InputString, const bool FreeInputAfter);
void RemoveFromString(struct String* restrict String, const size_t StartIndex, const long long RemoveCount);

bool CompareStrings(struct String* StringA, struct String* StringB);

#endif
