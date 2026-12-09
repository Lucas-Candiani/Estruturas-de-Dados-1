
#include <stdio.h>

int encontrarvalor(int vet[], int tamanho){
    int valor;
    int i;
    printf("Qual valor buscar no vetor? "); 
    scanf("%d", &valor);
    
    for(i = 0; i<tamanho; i++){
        if(valor==vet[i])
            return i;
        
    }
}


int main()
{
    int vetor[]={1,2,3,4,5};
    int casa; 

    casa = encontrarvalor(vetor, 5);
    
    printf("\n O valor esta na casa: %d", casa);
    return 0;
}