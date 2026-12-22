//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: SyntaxLib (Header)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#ifndef SYNTAXLIB_H
#define SYNTAXLIB_H

#include <stdbool.h> 
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define Function(ReturnType) ReturnType
#define Open (

#define While while (
#define For for (
#define Repeat do {
#define Until } while (!(

#define If if (
#define Elif } else if (
#define Else } else {
#define Switch switch(
#define Case(Condition) case (Condition):
#define Default default:
#define Jump goto

#define Not !
#define And &&
#define Or ||

#define BNot ~
#define BAnd &
#define BOr |

#define Then ){
#define End };
#define Stop ));
#define Close );
#define To ;
#define Set ;
#define Is } // Backwards Comp
#define As }

#define Return return
#define Const const
#define Static static
#define Inline inline
#define Restrict restrict
#define Continue continue;
#define Break break;

#define Struct struct{
#define Union union{
#define Enums enum{
#define Define typedef

#endif
