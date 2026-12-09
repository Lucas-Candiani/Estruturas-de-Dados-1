/*
    Recursividade
*/
#include <stdio.h>

void loop(int valor){
    printf("Valor: %d \n", valor);
    //Caso base
    if (valor ==0){
        printf("Boom......");
        return;
    } 
    loop(valor-1);
}

int main()
{
    loop(10);
    return 0;
}
