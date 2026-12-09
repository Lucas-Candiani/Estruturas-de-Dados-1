/*
Passagem por REFERENCIA (ENDEREÇO)
*/
#include <stdio.h>

void funcaoA(int a){
    printf("F.A: Valor de a antes : %d \n", a);
    a = a *10;
    printf("F.A: Valor de a depois : %d \n", a);
}

int funcaoB(int *p){
    printf("FB: Valor de p antes : %p \n", p); // ENDEREÇO DE p
    printf("FB: Valor de p antes : %d \n", *p); // Valor do endereço 
    *p = *p *100;

}

int main()
{
    int a = 20;
    printf("Main: Valor a antes: %d \n", a);
    funcaoA(a);
    printf("Main: Valor a depois: %d \n", a);
    printf("===============================\n");
    printf("Main: Endereco de a antes: %p \n", &a);
    funcaoB(&a);
    printf("Main: Valor a depois: %d \n", a); 
    return 0;
}
