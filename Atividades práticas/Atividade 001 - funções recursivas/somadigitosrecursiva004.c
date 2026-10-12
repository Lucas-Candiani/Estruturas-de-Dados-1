/*
Exercício 4– Soma dos Dígitos
Implemente uma função recursiva que receba um número inteiro não negativo n e retorne a soma de seus dígitos.
Exemplo:
---> Entrada
Um número inteiro n, com n ≥ 0.
1234 ⇒ 1+2+3+4=10
----> Saída 
A soma dos dígitos de n.
*/

#include <stdio.h>

/*
Para descobrir, primeiramente, quantas casas decimais o número digitado tem, pensei em utilizar a divisão por 10... Assim, no final, ou a sobra será 0 (se o valor for totalmente divisivel por 10) ou sobrará um valor de 1 a 9. Com isso, basta então dividir por 10 para diminuir o numero e soma-lo em sua sobra. Quando chegar em zero, sei que o valor foi dividido o máximo possivel e posso retornar 0 para finalizar a somatoria: 
*/

int somadigitos(int num){

    if (num == 0){
        return 0;
    } 
    return somadigitos(num/10)+num%10; 
}

int main(){

    int num;
    printf("| Digite um numero inteiro: ");
    scanf("%d", &num);

    printf("\n| A soma dos digitos de %d eh: %d ", num, somadigitos(num));
    return 0;
}