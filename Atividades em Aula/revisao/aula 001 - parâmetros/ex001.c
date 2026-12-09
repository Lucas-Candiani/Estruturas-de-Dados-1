#include <stdio.h>

int maximodoisnumeros(int num1, int num2){
    
    if(num1>num2)
        return num1;
        return num2; 
} 

int main()
{
    int num1, num2;
    
    printf("Digite o primeiro valor:");
    scanf("%d", &num1);
    printf("\n");
    
    printf("Digite o segundo valor:");
    scanf("%d", &num2);
    printf("\n");
    
    printf("%d", maximodoisnumeros(num1,num2));
    return 0;
}
