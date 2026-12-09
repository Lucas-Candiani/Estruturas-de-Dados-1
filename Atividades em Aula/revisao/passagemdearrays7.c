/*
Passagem de arrays
*/
#include <stdio.h>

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
    
   zerar(a,5);
   for(int i=0; i<5; i++){
       printf("%d", a[i]);
   }
   return 0;
}
