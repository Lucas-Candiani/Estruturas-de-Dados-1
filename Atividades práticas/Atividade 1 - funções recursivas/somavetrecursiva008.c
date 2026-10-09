/*
Exercício 8– Soma dos Elementos de um Vetor
Implemente uma função recursiva que calcule a soma dos elementos de um vetor.
---> Entrada
Na primeira linha, um inteiro n.
Na segunda linha, n inteiros.
---> Saída
A soma dos elementos do vetor.
*/

#include <stdio.h>

/*
    A lógica deste é semelhante ao exercício anterior, a diferença é que agora sempre irei retornar decrementando o tamanho e somando a posição atual do vetor. O caso base é tam==0, que retorna 0 > elemente neutro da soma. 
*/
int somavetor(int vetor[], int tam);
void preenchevetor(int vetor[], int tam);

int main(){
    int n; //tamanho do vetor

//=========== Recebo o tamanho do vet =========//
    printf("| Digite o tamanho do vetor: \n");
    scanf("%d", &n);

//======= Chamo a função para preencher o vetor =======//
    int vet[n];
    printf("| Preencha o vetor: \n");
    preenchevetor(vet, n);

//======= Imprimo a resposta =======//
    printf("| A soma dos elementos do vetor e igual a: %d \n", somavetor(vet, n));

    return 0;
}
 
void preenchevetor(int vetor[], int tam){
    int i;
    for(i=0; i<tam; i++){
        printf("|[%d] = ", i);
        scanf("%d", &vetor[i]); 
        printf("\n");
    }
    printf("| end |\n");
}

int somavetor(int vetor[], int tam){
    if(tam==0){
        return 0; 
    } 
    return somavetor(vetor, tam-1)+vetor[tam-1];
}