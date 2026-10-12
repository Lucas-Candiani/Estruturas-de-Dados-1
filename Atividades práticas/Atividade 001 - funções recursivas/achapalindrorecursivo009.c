/*
Exercício 9 – Verificar Palíndromo
Implemente uma função recursiva que verifique se uma palavra é palíndroma.
Uma palavra é palíndroma quando pode ser lida da mesma forma da esquerda para a direita e
da direita para a esquerda.
Exemplos:
arara
radar
ana
--> Entrada
Uma palavra sem espaços.
Saída
--> Imprima:
SIM
se for palíndromo, ou
NÃO em caso de falha
*/

#include <stdio.h>
#include <string.h>

/*
    Uma palavra é palíndroma se for lida da mesma forma da esquerda para a direita e da direita para a esquerda. Assim, se a palavra possuir uma quantidade par de caracteres é aferivel que ao comparar a primeira letra com a ultima, elas devem ser iguais e assim consecutivamente com as do meio. Nesse cenário, o problema será em palavras ímpares, que no final sobra apenas uma letra, entretanto, se a palavra possuir apenas uma letra, ela também é palíndroma... então tanto se ela terminar em 1 (ímpar) quanto em 0 (par) ela é palíndroma.
    Portanto, há dois pontos de parada: se A[comeco] != A[ultima] -> retorne 0 (não é palíndroma); e se no final, a variável "comeco" igualar ou ultrapassar a ultima, significa que a palavra terminou. Logo, se ela terminou, significa que a palavra passou por todas as possibilidades de retornar 0 e não ser palíndroma. 

*/

int achapalindro(char word[], int tam, int comeco);

int main(){
    char palavra[40];

    printf("| Digite uma palavra para verificar se ela eh palindroma ou nao: \n");
    fgets(palavra, sizeof(palavra), stdin);
    palavra[strcspn(palavra, "\n")] = '\0'; // Tamanho bruto sem \0 do final. 

    int tamanho = strlen(palavra);

    if(achapalindro(palavra, 0, tamanho-1)==1){
        printf("| SIM \n");        
    } else {
        printf("| NAO \n"); 
    }

    return 0;
}

int achapalindro(char word[], int comeco, int tam){

    if(word[comeco] != word[tam]) { //Se a primeira letra for diferente da ultima, já retorna 0
        return 0;
    }
    if(comeco >= tam){ //Se o comeco passar ou igualar, acabou a palavra.
        return 1;
    }
    //Se a letra inicial for igual a ultima... corta-se as duas pontas da palavra e segue a comparação [arara] -> [xrarx]
    return achapalindro(word, comeco+1, tam-1);
}