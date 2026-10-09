/*
Exercício 7– Contar Ocorrências em um Vetor
Implemente uma função recursiva que conte quantas vezes um valor x aparece em um vetor.

---> Entrada
Na primeira linha, um inteiro n, representando o tamanho do vetor.
Na segunda linha, n inteiros.
Na terceira linha, o valor x a ser procurado.
---> Saída
A quantidade de vezes que x aparece no vetor

*/

#include <stdio.h>

/*
    Para resolver esse exercício, o ponto chave foi apenas identificar quando o valor[x] é igual ao valor procurado e retornar 1 junto com a redução do vetor... Assim, foi possivel soluciona-lo com dois testes -> if(tam<0), para identificar se o vetor acabou, e outra condicional para verificar se a posição do vetor em análise no momento é igual ao n_procurado, se for, ele retorna a própria função com >tamanho menor< + 1 que contabiliza um valor encontrado. Senão ele apenas decrementa o tamanho criando outra pilha para análise até acabar o vet. 
*/
int contaocorrencia(int vetor[], int tam, int buscar);
void preenchevetor(int vetor[], int tam);

int main(){
    int n; 
    int n_procurado; 

//=========== Recebo o tamanho do vet =========//
    printf("| Digite o tamanho do vetor: \n");
    scanf("%d", &n);

//======= Chamo a função para preencher o vetor =======//
    int vet[n];
    printf("| Preencha o vetor: \n");
    preenchevetor(vet, n);

//======= Recebo qual numero procurar no vet =======//
    printf("| Qual valor gostaria de procurar a ocorrencia?: \n");
    scanf("%d", &n_procurado);

    printf("| O valor >%d< aparece %d vezes no vetor",n_procurado ,contaocorrencia(vet, n, n_procurado));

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

int contaocorrencia(int vetor[], int tam, int buscar){
    if(tam<0){  //Vetor acabou... Não coloquei tam==0, porque eu gostaria que o zero também fosse verificado.
        return 0;
    }
    if(vetor[tam]==buscar){ //Se posição atual = numero procurado, cria outra pilha de verificação e soma 1...
        return contaocorrencia(vetor, tam-1, buscar)+1; 
    }
    return contaocorrencia(vetor, tam-1, buscar); //Senão, crie outra pilha de análise sem adicionar 1. 
}