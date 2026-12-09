#include <stdio.h>

int conta_x(int v[], int n, int x){

    if(n==0){
        return 0;
    }
    if(v[n-1] == x){
        return conta_x(v, n-1, x) + 1; 
    }
    return conta_x(v, n-1, x);   
}

int main(){
    int v[]={2,2,2,7};
    int x= 2;

    printf("Quantidade de vezes que %d aparece no vetor: %d", x, conta_x(v, 4, x));
}