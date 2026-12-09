#include <stdio.h>


int fatorial(int n){
    
    if(n==0){
        return 1;
    } else {
        return (n*fatorial(n-1));
    }
}

int main(){
    int valor;
    printf("digite um numero que deseja encontrar seu fatorial");
    scanf("%d", &valor);
    printf("O fatorial de %d e : %d", valor, fatorial(valor)); 
}