/*
Exercício 6– MDC Recursivo
Implemente uma função recursiva para calcular o MDC de dois números inteiros positivos
usando o algoritmo de Euclides.
A ideia é:
O caso-base ocorre quando: b = 0; 
Nesse caso: mdc(a,0) = a
---> Entrada
Dois inteiros positivos:
a b
---> Saída
O MDC entre a e b.
*/

#include <stdio.h>

/*
   O algoritmo de Euclides:  Inicia-se dividindo a e b. O Quociente vai em cima, quanto resta da divisão vai embaixo... em seguida o resto sobe para  
   a coluna principal e o b é divido por ele repetindo o processo.
 
Quociente  | 2  | 1  | 2  |
        -------------------------   
        48 | 18 | 12 | > 6 < |
        --------------------------
Resto      | 12 | 6  | 0  |             Quando chega em zero, é possivel descobrir que o MDC é o valor acima dele. Portanto, o que realmente importa é o resto
*/

int mdc(int a, int b){
    if(b == 0){
        return a;
    }
    return mdc(b , a%b);
}

int main(){

    int a = 48;
    int b = 18; 
    printf("| O maximo divisor comum de %d e %d e: %d", a, b, mdc(a,b));

    return 0;
}