#include "parse.h"

/*
#define REDIRECT_ADR(num) do { *(cpu->byte_cod) = (num); (cpu->byte_cod)++; (*count)++; } while(0)

int asmToByte(char* str_code, CPU* cpu, int* count) {
    assert_cpu(cpu);
    #ifdef FLAG_DEBUG
    printf("[%d] - [%s]\n", *count, str_code);
    #endif
    char cmd[32] = {0};
    char arg[32] = {0};
    double num = 0;


    if (sscanf(str_code, "%31s %31s", cmd, arg) <= 0) return 0;

    if (strcmp(cmd, "PUSH") == 0) {
        if (isalpha(arg[0])) {
            REDIRECT_ADR(PUSHr);

            if (strcmp(arg, "AX") == 0)      REDIRECT_ADR(AX);
            else if (strcmp(arg, "BX") == 0) REDIRECT_ADR(BX);
            else if (strcmp(arg, "CX") == 0) REDIRECT_ADR(CX);
            else if (strcmp(arg, "DX") == 0) REDIRECT_ADR(DX);

        }
        else {
            REDIRECT_ADR(PUSH);
            sscanf(arg, "%lf", &num);
            REDIRECT_ADR(num);
        }
    }

    else if (strcmp(cmd, "POP") == 0) {
        REDIRECT_ADR(POP);
        if (strcmp(arg, "AX") == 0)      REDIRECT_ADR(AX);
        else if (strcmp(arg, "BX") == 0) REDIRECT_ADR(BX);
        else if (strcmp(arg, "CX") == 0) REDIRECT_ADR(CX);
        else if (strcmp(arg, "DX") == 0) REDIRECT_ADR(DX);
    }

    else if (strcmp(cmd, "HLT") == 0)  REDIRECT_ADR(HLT);
    else if (strcmp(cmd, "ADD") == 0)  REDIRECT_ADR(ADD);
    else if (strcmp(cmd, "SUB") == 0)  REDIRECT_ADR(SUB);
    else if (strcmp(cmd, "DIV") == 0)  REDIRECT_ADR(DIV);
    else if (strcmp(cmd, "OUT") == 0)  REDIRECT_ADR(OUT);
    else if (strcmp(cmd, "MUT") == 0)  REDIRECT_ADR(MUT);
    else if (strcmp(cmd, "IN") == 0)   REDIRECT_ADR(IN);
    else if (strcmp(cmd, "RET") == 0)  REDIRECT_ADR(RET);
    else if (strcmp(cmd, "MOD") == 0)  REDIRECT_ADR(MOD);
    else if (strcmp(cmd, "SQRT") == 0) REDIRECT_ADR(SQRT);

    else if (cmd[0] == ':') {
        sscanf(cmd, ":%lf", &num);
        cpu->labels[(int)num] = *count;
    }
    else if (strcmp(cmd, "PUSHm") == 0 ) {
        REDIRECT_ADR(PUSHm);

        if (arg[1] == 'A')      REDIRECT_ADR(AX);
        else if (arg[1] == 'B') REDIRECT_ADR(BX);
        else if (arg[1] == 'C') REDIRECT_ADR(CX);
        else if (arg[1] == 'D') REDIRECT_ADR(DX);
    }

    else if (strcmp(cmd, "POPm") == 0) {
        REDIRECT_ADR(POPm);
        if (arg[1] == 'A')      REDIRECT_ADR(AX);
        else if (arg[1] == 'B') REDIRECT_ADR(BX);
        else if (arg[1] == 'C') REDIRECT_ADR(CX);
        else if (arg[1] == 'D') REDIRECT_ADR(DX);
    }

    else {
        if (strcmp(cmd, "JMP") == 0)       REDIRECT_ADR(JMP);
        else if (strcmp(cmd, "JAE") == 0)  REDIRECT_ADR(JAE);
        else if (strcmp(cmd, "JBE") == 0)  REDIRECT_ADR(JBE);
        else if (strcmp(cmd, "JNE") == 0)  REDIRECT_ADR(JNE);
        else if (strcmp(cmd, "JA") == 0)   REDIRECT_ADR(JA);
        else if (strcmp(cmd, "JB") == 0)   REDIRECT_ADR(JB);
        else if (strcmp(cmd, "JE") == 0)   REDIRECT_ADR(JE);
        else if (strcmp(cmd, "CALL") == 0) REDIRECT_ADR(CALL);
        sscanf(arg, ":%lf", &num);
        REDIRECT_ADR(num);
    }

    return 0;
}


void astToAsm(Node_t* ast)
{

}

*/