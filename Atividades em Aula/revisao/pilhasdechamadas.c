/*
PILHAS DE CHAMADAS
*/
#include <stdio.h>

void funcaoA(){
    printf("funcao A em execucao\n");
}

void funcaoB(){
    funcaoA();
    printf("funcao B em execucao\n");
}

int main()
{
    printf("Inicio\n");
    funcaoB();
    printf("FIM\n");
    return 0;
}
