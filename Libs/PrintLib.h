//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// DESCRIPTION //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// NAME: PrintLib (Header)

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//--// CODE //--
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#ifndef PRINTLIB_H
#define PRINTLIB_H

#include <stdio.h>
#include <stdbool.h>

#include "../Libs/SyntaxLib.h"

Static Inline Function(void) PrintInt Open int x Then printf("%d", x); End
Static Inline Function(void) PrintFloat Open float x Then printf("%f", x); End
Static Inline Function(void) PrintDouble Open double x Then printf("%f", x); End
Static Inline Function(void) PrintSizeT Open size_t x Then printf("%zu", x); End
Static Inline Function(void) PrintLong Open long x Then printf("%ld", x); End
Static Inline Function(void) PrintLongLong Open long long x Then printf("%lld", x); End
Static Inline Function(void) PrintBool Open bool x Then printf("%s", x ? "true" : "false"); End
Static Inline Function(void) PrintStringC Open const char* x Then printf("%s", x); End
Static Inline Function(void) PrintNone Open void Then printf(" "); End

#define PRINT_LIB_PrintType(x); _Generic((x), \
    int: PrintInt, \
    float: PrintFloat, \
    double: PrintDouble, \
    size_t: PrintSizeT, \
    long: PrintLong, \
    long long: PrintLongLong, \
    bool: PrintBool, \
    char*: PrintStringC, \
    default: PrintNone \
)(x)

#define PRINT_LIB_EvaluateArguments1(SingleArg) PRINT_LIB_PrintType(SingleArg)

#define PRINT_LIB_EvaluateArguments2(SingleArg, Args...) PRINT_LIB_PrintType(SingleArg) PRINT_LIB_EvaluateArguments1(Args)
#define PRINT_LIB_EvaluateArguments3(SingleArg, Args...) PRINT_LIB_PrintType(SingleArg) PRINT_LIB_EvaluateArguments2(Args)
#define PRINT_LIB_EvaluateArguments4(SingleArg, Args...) PRINT_LIB_PrintType(SingleArg) PRINT_LIB_EvaluateArguments3(Args)
#define PRINT_LIB_EvaluateArguments5(SingleArg, Args...) PRINT_LIB_PrintType(SingleArg) PRINT_LIB_EvaluateArguments4(Args)
#define PRINT_LIB_EvaluateArguments6(SingleArg, Args...) PRINT_LIB_PrintType(SingleArg) PRINT_LIB_EvaluateArguments5(Args)
#define PRINT_LIB_EvaluateArguments7(SingleArg, Args...) PRINT_LIB_PrintType(SingleArg) PRINT_LIB_EvaluateArguments6(Args)
#define PRINT_LIB_EvaluateArguments8(SingleArg, Args...) PRINT_LIB_PrintType(SingleArg) PRINT_LIB_EvaluateArguments7(Args)

#define PRINT_LIB_CountArgsN(_1, _2, _3, _4, _5, _6, _7, _8, N, ...) N
#define PRINT_LIB_CountArgs(Args...) PRINT_LIB_CountArgsN(Args, 8, 7, 6, 5, 4, 3, 2, 1)

#define PRINT_LIB_DispatchPrint(N) PRINT_LIB_EvaluateArguments##N
#define PRINT_LIB_Distpatch(N) PRINT_LIB_DispatchPrint(N)

#define Print(Arguments...) do { \
    PRINT_LIB_Distpatch(PRINT_LIB_CountArgs(Arguments))(Arguments); \
    printf("\n"); \
} while(0);

#endif