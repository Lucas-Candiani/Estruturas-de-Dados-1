/*
 Implementando Fibonacci com memorização
*/
#include <stdio.h>

int fib(int n){
    if(n<=1){
        return n;
    } else {
        return fib(n-1) + fib(n-2); 
    }
}

int fib_memo(int n, int memo[]){
    //Caso base
    if(n==1 || n==2){
        return 1;
    } 
    if(memo[n] !=-1){
        return memo[n];
    }
    memo[n] = fib_memo(n-1, memo) + fib_memo(n-2, memo); 
    return memo[n];
} 


int main()
{
    int i;
    int memo[99];
    int n=5;
    for(i=0; i<100; i++){
        memo[i]= -1;
    }
    
    memo[1]=1;
    memo[2]=1;
    
    for(i=1; i<=10; i++){
        printf("%d, ", fib_memo(i,memo));
    }

    
    return 0;
}


