//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: LogateMain (C)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "Includes/SyntaxLib.h"
#include "Includes/PrintLib.h"

Function(char*) ReadFile Open char* Filename Then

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

Function(bool) IsValidInputCount Open int ArgumentCount Then
    If Not (ArgumentCount < 2 Or ArgumentCount > 2) Then Return true; End

    Print("Wrong Argument Count!")
    Print("Logate Compiler Input Format '<LOGATE_EXECUTABLE> <FILE_NAME>' ")

    Return false;
End

Function(int) main Open int ArgumentCount, char* Arguments[] Then

    If Not IsValidInputCount(ArgumentCount) Then Return 1; End

    char* FileName = Arguments[1];
    char* FilePtr = ReadFile(FileName);

    Print("Starting Compilation Of ", FileName)

    Return 0; 
End