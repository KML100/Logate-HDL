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

#define OpenFile(FileName, Config) fopen((FileName), (Config));
#define CloseFile(FilePtr) fclose((FilePtr));
#define ReadFile(FilePtr, FileLength, ElementSize, TargetBuffer) fread((TargetBuffer), (ElementSize), (FileLength), (FilePtr));
#define FileStreamOffset(FilePtr) ftell((FilePtr));
#define SetFileStreamOffset(FilePtr, Origin, Offset) fseek((FilePtr), (Offset), (Origin));

Function(char*) LoadFileToBuffer Open char* FileName Then

    FILE* FilePtr = OpenFile(FileName, "rb")
    If FilePtr == NULL Then 
        Print("Error: Could not open File ", FileName) 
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

