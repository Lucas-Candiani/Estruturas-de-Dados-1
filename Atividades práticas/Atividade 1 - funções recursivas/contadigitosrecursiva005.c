/*
Exercício 5– Contar Dígitos
Implemente uma função recursiva que conte quantos dígitos existem em um número inteiro não negativo.
Exemplo:
possui 4 dígitos.
--> Entrada
Um número inteiro n, com n ≥ 0.
--> Saída
A quantidade de dígitos de n.
Observação
Considere que o número 0 possui 1 dígito.
*/

#include <stdio.h>

/*
Nesse exercício o que complica é o fato de 0 possuir 1 dígito. Em suma, não posso utilizar num == 0 -> return 0. Para burlar isso, pensei em usar o <10... se o valor é menor que 10, então cheguei na ultima casa dele, não importa quem seja, vai retornar 1
*/

int contadigitos(int num){

    if (num < 10){
        return 1; 
    }
    return contadigitos(num/10)+1;
}

int main(){

    int num;
    printf("| Digite um numero inteiro positivo: ");
    scanf("%d", &num);

    printf("\n| O numero %d possui > %d < digitos", num, contadigitos(num));
    return 0;
}