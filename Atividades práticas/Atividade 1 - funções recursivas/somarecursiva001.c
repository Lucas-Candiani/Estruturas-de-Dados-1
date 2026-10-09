/*
Exercício 1 – Soma de 1 até N
Implemente uma função recursiva que receba um número inteiro n e retorne a soma:
1 + 2 + 3 + · · · + n
*/

#include <stdio.h>

int soma_N(int n){
    if(n == 0){ //Quando n ==0 significa que todos os valores até n foram percorridos
        return 0;
    } else {
        return soma_N(n-1)+n;
    }
}

int main(){
    int n = 10;
    printf("| A soma recursiva de %d eh: %d", n, soma_N(n));
    return 0;
}
