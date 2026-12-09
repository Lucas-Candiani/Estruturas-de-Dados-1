/*
Escopo de variáveis 
*/
#include <stdio.h>

void funcaoA(int a){
    printf("F.A: Valor de a antes : %d \n", a);
    a = a *10;
    printf("F.A: Valor de a depois : %d \n", a);
}

int main()
{
    int a = 20;
    printf("Main: Valor a antes: %d \n", a);
    funcaoA(a);
    printf("Main: Valor a depois: %d \n", a);
    return 0;
}
