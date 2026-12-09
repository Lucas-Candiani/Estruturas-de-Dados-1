
#include <stdio.h>

int maior(int a, int b);

int main(void){
    
    printf("%d\n",maior(10,7));
    return 0;
}

int maior(int a, int b){
    if (a>b) return a;
    return b;
}