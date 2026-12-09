
#include <stdio.h>

int soma(int x, int y){
    return x + y;
}

int main()
{
    //Processamento
    int a = 10;
    int b = 30;
    int r = soma(a,b);
    
    printf("Resultado da soma: %d+%d =%d", a, b,soma(a,b));

    return 0;
}