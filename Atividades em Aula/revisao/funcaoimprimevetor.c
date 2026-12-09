/*
Passagem de arrays
*/
#include <stdio.h>
void imprimeVetor(int vetor[],int tamanho){
    int i = 0;
    for(i=0; i<5; i++){
       printf("[%d] = %d\n", i, vetor[i]);
   }
}

void zerar(int vetor[], int tamanho){
    for(int i =0; i<tamanho; i++){
        vetor[i]=0;
    }
}

int main()
{
   int a[] = {1,2,3,4,5};
   for(int i=0; i<5; i++){
       printf("%d", a[i]);
   }
    printf("\n");
    
    printf("======= imprime vetor ====== \n");
   imprimeVetor(a,5);
   
   printf("\n");
    
    printf("======= Zera o vetor ====== \n");
   zerar(a,5);
   imprimeVetor(a,5);
   
   
   
   return 0;
}

