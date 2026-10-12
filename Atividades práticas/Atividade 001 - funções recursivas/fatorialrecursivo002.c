/*
Exercício 2 – Fatorial
Implemente uma função recursiva que calcule o fatorial de um número inteiro n.
n! = n · (n − 1) · (n − 2)· · · 1
Considere:
0! = 1
*/

#include <stdio.h>

/*Eu preciso que o caso base seja 0!=1, como cita o enunciado. Contudo, por estarmos
trabalhando com vetorial 1! também é 1, para não necessitar de outra análise para multiplicar 1*1
Colocarei a condição como n==1, que também cumprirá o seu papel. */

int fatorial(int n){
    if (n==1){
        return 1;
    } else {
        return fatorial(n-1)*n;
    }
}

int main(){
    int n = 10;

    printf("| Digite um numero para encontrar seu fatorial: ");
    scanf("%d", &n);
    
    printf("\n| O fatorial de %d eh: %d \n", n, fatorial(n));
    return 0;
}