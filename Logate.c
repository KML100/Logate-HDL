//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: LogateMain (C)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "Includes/SyntaxLib.h"
#include "Includes/PrintLib.h"
#include "Includes/MemoryLib.h"
#include "Includes/ArrayLib.h"
#include "Includes/StringLib.h"

#include "CompilerIncludes/LexicalAnalyzer.h"

#define OpenFile(FileName, Config) fopen((FileName), (Config))
#define CloseFile(FilePtr) fclose((FilePtr))
#define ReadFile(FilePtr, FileLength, ElementSize, TargetBuffer) fread((TargetBuffer), (ElementSize), (FileLength), (FilePtr))
#define FileStreamOffset(FilePtr) ftell((FilePtr))
#define SetFileStreamOffset(FilePtr, Origin, Offset) fseek((FilePtr), (Offset), (Origin))

Function(char*) ReadWholeFile Open char* Filename Then

    FILE* File = fopen(Filename, "rb");
    If File == NULL Then
        Print("Error: Could not open File ", Filename);
        Return NULL;
    End

    fseek(File, 0, SEEK_END);
    long FileLenght = ftell(File);
    fseek(File, 0, SEEK_SET);

    char* FileBuffer = malloc(FileLenght + 1);
    If FileBuffer == NULL Then
        fclose(File);
        Return NULL;
    End

    long SuccessfullyReadBytes = fread(FileBuffer, 1, FileLenght, File);
    If Not (SuccessfullyReadBytes == FileLenght) Then 
        fclose(File);
        free(FileBuffer);
        Return NULL; 
    End

    FileBuffer[FileLenght] = '\0'; // Null terminator

    fclose(File);
    Return FileBuffer;
End

Function(bool) ValidateCommandLineInput Open int ArgumentCount, char* Arguments[] Then
    If Not (ArgumentCount < 2 Or ArgumentCount > 2) Then Return true; End

    // for now only an argument count validation

    Print("Incorrect Input Format! Example: ./<LOGATE_EXECUTABLE_PATH> <FILE_PATH> <COMPILER_FLAGS>")

    Return false;
End


Function(int) main Open int ArgumentCount, char* Arguments[] Then
    If Not ValidateCommandLineInput(ArgumentCount, Arguments) Then Return 1; End

    char* FileName = Arguments[1];
    char* FilePtr = ReadWholeFile(FileName);

    Print("Compiling: ", FileName, "!")

    Array TokenArray = LexicallyAnalyze(FilePtr);

    Print("Debug Token Array!")

    For ArrayOnce(Index, TokenArray) Then
        Token* IndexToken = (Token*)ReadInArray(TokenArray, Index);
        char* StringC = CreateStringC(IndexToken->TokenString);

        Print(StringC)
        FreeMemory(StringC)
    End

    Print("Finished Compilation!")

    Return 0; 
End