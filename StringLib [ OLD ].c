//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: StringLib (Code)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include <stdio.h>
#include <string.h>

#include "../Includes/SyntaxLib.h"
#include "../Includes/MemoryLib.h"
#include "../Includes/PrintLib.h"

#define GetStringLengthC(StringPtr) strlen((StringPtr))

typedef struct String{
    char* ContentPtr;

    size_t Length;
    size_t AllocatedLength;
} String;

typedef struct ConvertedStringC{
    char* String;
    size_t Length;
} ConvertedStringC;

const size_t STRING_STRUCT_SIZE = sizeof(struct String);
const size_t CONVERTED_STRUCT_SIZE = sizeof(struct ConvertedStringC);

const float ALLOCATED_MAX_RATIO = 2.0;
const int STRING_EXPANSION_FACTOR = 2.0;
const size_t NULL_STRING_INIT_SIZE = 10;

struct String* CreateString(const char* restrict StringC){

    struct String* NewStringPtr = AllocateMemory(STRING_STRUCT_SIZE);
    if (NewStringPtr == NULL){return NULL;};
    
    size_t StringLengthC = 0;
    bool IsStringNULL = StringC == NULL;
    if (!IsStringNULL){StringLengthC = GetStringLengthC(StringC);};
   
    size_t NewAllocationSize = 0;
    bool IsStringNone = StringC == NULL || StringLengthC <= 0;
    if (IsStringNone){
        NewAllocationSize = NULL_STRING_INIT_SIZE;
    } else {
        NewAllocationSize = StringLengthC;
    };

    char* NewContentPtr = AllocateMemory(NewAllocationSize);
    if (NewContentPtr == NULL){
        FreeMemory(NewStringPtr);
        return NULL;
    };

    if (!IsStringNone){CopyMemory(StringC, NewContentPtr, StringLengthC);};

    NewStringPtr->ContentPtr = NewContentPtr;

    NewStringPtr->AllocatedLength = NewAllocationSize;
    NewStringPtr->Length = StringLengthC;

    return NewStringPtr;
};

void ClearString(struct String** restrict StringPtr){
    if (StringPtr == NULL){return;}; 

    struct String* String = *StringPtr;
    if (String == NULL){return;};

    FreeMemory(String->ContentPtr);
    FreeMemory(String);

    *StringPtr = NULL;
    return;
}; 

struct ConvertedStringC* ConvertFromString(const struct String* restrict String){
    if (String == NULL){return NULL;};

    struct ConvertedStringC* NewConvertedStringC = AllocateMemory(CONVERTED_STRUCT_SIZE);
    if (NewConvertedStringC == NULL){return NULL;};

    size_t StringLengthC = String->Length +1;
    char* NewStringC = AllocateMemory(StringLengthC);

    if (NewStringC == NULL){
        FreeMemory(NewConvertedStringC);
        return NULL;
    }

    CopyMemory(String->ContentPtr, NewStringC, String->Length);
    NewStringC[String->Length] = '\0';

    NewConvertedStringC->Length = StringLengthC;
    NewConvertedStringC->String = NewStringC;

    return NewConvertedStringC;
};

void ClearConvertedStringC(struct ConvertedStringC** restrict StringPtrC){
    if (StringPtrC == NULL){return;};

    struct ConvertedStringC* StringC = *StringPtrC;
    if (StringC == NULL){return;};

    FreeMemory(StringC->String);
    FreeMemory(StringC);

    *StringPtrC = NULL;
    return;
};

/*

struct String* CopyString(const struct String* restrict SourceString){

};

void AppendToString(struct String* TargetString, const int Position, struct String* InputString, const bool FreeInputAfter){
    if (Position > 0){
        // at the end of the string

        return;
    };

    // at the start of the string

    return;
};

*/

void WriteToString(struct String* restrict TargetString, const size_t ToIndex, struct String* InputString, const bool FreeInputAfter){
    if (TargetString == NULL){return;};
    if (InputString == NULL){return;};

    if (ToIndex < 1){return;};

    size_t InputStringLength = InputString->Length;
    size_t TargetStringLength = TargetString->Length;
    if (InputStringLength <= 0){return;};

    Print("STARTED!");

    size_t NewStringLength = ToIndex + InputStringLength;
    if (TargetStringLength > NewStringLength){NewStringLength = TargetStringLength;};

    Print(NewStringLength);

    if (NewStringLength > TargetString->AllocatedLength){

        size_t NewAllocatedLength = NewStringLength * STRING_EXPANSION_FACTOR;
        char* NewContentPtr = realloc(TargetString->ContentPtr, NewAllocatedLength);
        if (NewContentPtr == NULL){return;};
        
        TargetString->ContentPtr = NewContentPtr;
        TargetString->AllocatedLength = NewAllocatedLength;
    };

    size_t ForStartIndex = ToIndex;
    if (ToIndex > TargetStringLength){ForStartIndex = TargetStringLength;};

    char* TargetStringContentPtr = TargetString->ContentPtr;
    char* InputStringContentPtr = InputString->ContentPtr;
    for(size_t Index = 0; Index < InputStringLength; Index++){
        size_t TargetIndex = ForStartIndex + Index;
        TargetStringContentPtr[TargetIndex] = InputStringContentPtr[Index];
    };

    if (!FreeInputAfter){return;};
    ClearString(&InputString);
};

void RemoveFromString(struct String* restrict String, const size_t StartIndex, const long long RemoveCount){
    if (String == NULL){return;};
    if (StartIndex < 1){return;};

    size_t StringLength = String->Length;
    if (StartIndex > StringLength){return;};

    bool IsNegativeRemoveCount = RemoveCount <= 0;
    bool IsRemoveOutOfScope = (StartIndex + RemoveCount) > StringLength;
    if (IsNegativeRemoveCount || IsRemoveOutOfScope){String->Length = StartIndex -1; return;};

    char* ContentPtr = String->ContentPtr;
    for (size_t Index = StartIndex + RemoveCount -1; Index < StringLength; Index++){
        size_t TargetIndex = Index - RemoveCount;
        ContentPtr[TargetIndex] = ContentPtr[Index];
    };

    size_t NewStringLength = StringLength - RemoveCount;
    String->Length = NewStringLength;
    if (NewStringLength == 0){return;};

    float RatioToAllocated = String->AllocatedLength / NewStringLength;
    if (RatioToAllocated < ALLOCATED_MAX_RATIO){return;};

    char* NewContentPtr = ReallocateMemory(ContentPtr, StringLength);
    if (NewContentPtr == NULL) {return;}

    String->ContentPtr = NewContentPtr;
    String->AllocatedLength = StringLength;
};

/*

struct String* ConcatStrings(struct String* StringA, struct String* StringB, const bool FreeBothAfter){

};

*/

bool CompareStrings(struct String* StringA, struct String* StringB){
    if (StringA == NULL || StringB == NULL){return false;};

    size_t StringALength = StringA->Length;
    if (StringALength != StringB->Length){return false;};

    char* StringAContentPtr = StringA->ContentPtr;
    char* StringBContentPtr = StringB->ContentPtr;

    for(size_t Index=0; Index < StringALength; Index++){
        if (StringAContentPtr[Index] == StringBContentPtr[Index]){continue;};

        return false;
    };

    return true;
};

