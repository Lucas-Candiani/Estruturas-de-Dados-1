
#include <stdio.h>


void trocardoisvalores(int *num1, int *num2){
    int aux;
    aux = *num1;
    
    *num1= *num2;
    *num2= aux;
}

int main()
{
    int num1, num2;
    
    printf("Digite o primeiro valor:");
    scanf("%d", &num1);
    printf("\n");
    
    printf("Digite o segundo valor:");
    scanf("%d", &num2);
    printf("\n");
    
    trocardoisvalores(&num1, &num2);
    printf("Agora os valores são n1 = %d e n2 = %d", num1, num2);
    return 0;
}