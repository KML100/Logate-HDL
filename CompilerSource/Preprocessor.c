//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: FileHandler (C)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "../Includes/SyntaxLib.h"
#include "../Includes/PrintLib.h"
#include "../Includes/MemoryLib.h"
#include "../Includes/StringLib.h"

#include "../CompilerData/PreprocessingData.h"

#define OpenFile(FilePath, Config) fopen((FilePath), (Config));
#define CloseFile(FilePtr) fclose((FilePtr));
#define ReadFile(FilePtr, FileLength, ElementSize, TargetBuffer) fread((TargetBuffer), (ElementSize), (FileLength), (FilePtr));
#define FileStreamOffset(FilePtr) ftell((FilePtr));
#define SetFileStreamOffset(FilePtr, Origin, Offset) fseek((FilePtr), (Offset), (Origin));

Const char FILE_CHAIN_KEYWORD[] = "Connect";

Static Function(char*) LoadFileToBuffer Open char* FilePath Then

    Print("Opening ", FilePath)

    FILE* FilePtr = OpenFile(FilePath, "rb")
    If FilePtr == NULL Then 
        Print("Error: Could not open File ", FilePath) 
        Return NULL; 
    End

    SetFileStreamOffset(FilePtr, SEEK_END, 0)
    long FileLength = FileStreamOffset(FilePtr)
    SetFileStreamOffset(FilePtr, SEEK_SET, 0)

    char* FileBuffer = UnsafeAllocateMemory(FileLength + 1);
    If FileBuffer == NULL Then CloseFile(FilePtr) Return NULL; End

    long SuccessfullyReadBytes = ReadFile(FilePtr, FileLength, 1, FileBuffer);
    If SuccessfullyReadBytes == FileLength Then
        CloseFile(FilePtr);

        FileBuffer[FileLength] = '\0';
        Return FileBuffer;
    End

    CloseFile(FilePtr);
    FreeMemory(FileBuffer);

    Return NULL; 
End

Static Function(PATH_CHARACTER_CLASS) GetClass Open char Character Then
    Return PATH_CHARACTER_CLASS_TABLE[(uint8_t)Character];
End

Static Function(String) GetChildFilePath Open char* ContentPtr Then

    String PathString = CreateString(NULL, 48);
    While Not (*ContentPtr == '\n') And Not (*ContentPtr == '\0') Then
        Switch GetClass(*ContentPtr) Then
            Case(VALID)
                AppendInStringAsStringC(PathString, ContentPtr, 1);

                *ContentPtr = ' ';

                Break
            Case(INVALID) 
                Break
            Default 
                Break
        End

        ContentPtr++;
    End

    Return PathString;
End

Static Function(void) PerformPreprocessing Open char* FilePath, String MainString, Array DublicateFiles Then

    char* StringC = LoadFileToBuffer(FilePath);
    String FileString = CreateString(StringC, 0);

    FreeMemory(StringC);

    String FileChainKeyword = CreateString(FILE_CHAIN_KEYWORD, 0);
    String FileChainBlank = CreateString(NULL, 10);
    
    For size_t Index = 0 To Index < GetStringSize(FileChainKeyword) To Index++ Then
        AppendInStringAsStringC(FileChainBlank, " ", 1);
    End

    Array FoundIndexes = FindSubStrings(FileString, FileChainKeyword);
    For ArrayOnce(ArrayIndex, FoundIndexes) Then

        size_t FoundIndex = *(size_t*)(ReadInArray(FoundIndexes, ArrayIndex));
        char* ContentPtr = StringContentAt(FileString, FoundIndex);
        String PathString = GetChildFilePath(ContentPtr + GetStringSize(FileChainKeyword));
        char* IndexFiledPath = CreateStringC(PathString);

        // check if dublicate file

        // update dublicate files

        WriteInString(FileString, FileChainBlank, FoundIndex, true);

        PerformPreprocessing(IndexFiledPath, MainString, DublicateFiles);

        FreeString(PathString);
        FreeMemory(IndexFiledPath)
    End

    Print("Appended To Main ", FilePath)
    AppendInString(MainString, FileString, false);

    FreeString(FileChainKeyword);
    FreeString(FileChainBlank);
    FreeString(FileString);
    FreeArray(FoundIndexes);

    Return;
End

Function(String) PreprocessFromFile Open char* FilePath Then

    String MainString = CreateString(NULL, 4064);
    Array DublicateFiles = CreateArray(64 * sizeof(String), sizeof(String), true);

    PerformPreprocessing(FilePath, MainString, DublicateFiles);

    FreeArray(DublicateFiles);

    Return MainString;
End
