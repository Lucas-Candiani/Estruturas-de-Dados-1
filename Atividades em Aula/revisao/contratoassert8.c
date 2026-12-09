/*
 Contrato de Função com assert
*/
#include <stdio.h>
#include <assert.h>
int main()
{
    int n= 4;
    assert(n>=0);
    printf("Passou no teste \n");
    return 0;
}
