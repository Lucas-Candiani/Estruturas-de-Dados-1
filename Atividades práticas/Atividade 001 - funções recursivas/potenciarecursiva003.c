/*
Exercício 3– Potência Recursiva
Implemente uma função recursiva que calcule: base expoente
Considere expoente ≥ 0 
*/

#include <stdio.h>

int potencia(int base, int expoente){

    if (expoente==0){ //Todo número elevado a zero é igual a 1
        return 1;
    } else {
        //Nota-se que 2^5 é igual a: 2x2^4... que é igual a 2x2x2^3. Portanto, basta reduzir o expoente até chegar no caso base
        return potencia(base, expoente-1)*base; 
    }
    

}

int main(){
    int b = 2;
    int expo = 5; 
    
    printf("| %d ^ %d = %d \n", b, expo , potencia(b, expo));
    return 0;
}