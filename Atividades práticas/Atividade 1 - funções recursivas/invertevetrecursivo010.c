/*
Exercício 10 – Inverter um Vetor Recursivamente
Implemente uma função recursiva que inverta os elementos de um vetor.
Exemplo:
1 2 3 4 5
deve se tornar:
5 4 3 2 1
---> Entrada
Na primeira linha, um inteiro n.
Na segunda linha, n inteiros.
---> Saída
O vetor invertido
*/

#include <stdio.h>

/*Neste caso por a função "invertevetor" ser void apenas a chamada da função já funciona para a recursividade. Não há necessidade de else, quando "comeco" iguala ou fica maior que "fim" ela acaba. 
     0",1,2´                     indices 0+1 e 2-1 >>  
    [1,2,3] ->   inverte... ->                       1=1... -> encerra. 
--------------------------------------------------------------------------------
    0",1,2,3´                     indices 0+1 e 3-1>>  1",2'         >>                  2'3"
    [1,2,3,4] -> inverte... ->                      [4,2,3,1] ->  1<2?... inverte  -> [4,3,2,1] ->  3<2 ?? ENCERRA.
*/    

void invertevetor(int vetor[], int comeco , int fim);
void preenchevetor(int vetor[], int tam);
void imprime(int vetor[], int tam );

int main(){   
//=========== Recebo o tamanho do vet =========//
    int n; //Tamanho do vetor
    printf("| Digite o tamanho do vetor: \n");
    scanf("%d", &n);

//======= Chamo a função para preencher o vetor =======//
    int vet[n];
    printf("| Preencha o vetor: \n");
    preenchevetor(vet, n);

    printf("| Vetor original: \n");
    imprime(vet, n); 

//========= INVERTO ===============//
    printf("| Vetor invertido: \n");
    invertevetor(vet, 0, n-1); 
    imprime(vet, n);

    return 0;
}

void invertevetor(int vetor[], int comeco ,int fim){
                                    
    if(comeco<fim){ //Quando "comeco" igualar (em casos impares) a função encerra, e se ele ficar maior (em casos pares) também encerra.
        int aux = vetor[comeco];
        vetor[comeco]= vetor[fim];
        vetor[fim]= aux; 
        invertevetor(vetor, comeco + 1, fim -1); 
    } 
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

void imprime(int vetor[], int tam ){
    for(int i=0; i<tam; i++){
        printf("%d, ", vetor[i]);
    }
    printf("\n");
}
