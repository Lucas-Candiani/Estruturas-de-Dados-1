#include <stdio.h>

int fib(int n){
    if(n<=1){
        return n;
    } else {
        return fib(n-1) + fib(n-2); 
    }
}

int main(){
    int n = 7;
    printf("O fibonacci de %d eh: %d", n , fib(n));
    return 0; 
}