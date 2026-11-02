#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PRODUTOS 500

int c; //Variável GLOBAL de organização para limpeza do buffer

typedef struct{
int codigo;
char nome[60];
char categoria[30];
float preco;
int estoque;
} produto;

typedef struct {   //Estatisticas dos algoritmos de ordenação
long comparacoes;
long movimentacoes;
} estatisticas;

typedef struct {
long comparacoes;
} resultadoBusca;

void menu(void);
int cadastrar_produto(produto produtos[], int *qtd_produtos);
int valida_codigo(int codigo_temp ,produto produtos[], int *qtd_produtos); //Verifica se o código já foi inserido por odenação sequêncial 
void listar_produtos(produto produtos[], int *qtd_produtos);
int busca_sequencial_codigo(produto produtos[], int *qtd_produtos, int codigo, resultadoBusca *res_sequencial);
int busca_sequencial_nome(produto produtos[], int *qtd_produtos, char nome[]);
int compara_nome_minusculo(char nome1[], char nome2[]); //Função que compara os nomes em letras minusculas (auxiliar para a busca sequencial nominal) 
int busca_binaria_codigo(produto produtos[], int *qtd_produtos, int codigo, resultadoBusca *res_binaria);
void selection_sort(produto selection[],int *qtd_produtos, estatisticas *est);
void insertion_sort(produto insertion[], int *qtd_produtos, estatisticas *est);
void bubble_sort(produto bubble[], int *qtd_produtos, estatisticas *est);
void merge_sort_rec(produto merge[], int inicio, int fim , estatisticas *est );
void merge_part(produto merge[], int inicio, int meio, int fim, estatisticas *est);
void merge_sort_preco(produto merge[], int inicio, int fim ); 
void intercala_preco(produto merge[], int inicio, int meio, int fim); //Função merge para ordenar por preço.
void listar_estoque_baixo(produto produtos[],int *qtd_produtos, int indice_alerta);
void comparar_buscas(int pos_seq, resultadoBusca *res_binaria, int pos_bin, resultadoBusca *res_sequencial);
void troca(produto *a, produto *b);
void copiar_vetor(produto destino[], produto origem[], int *qtd_produtos);
void salvar_produtos_txt(produto produtos[], int *qtd_produtos, const char *nome_arquivo);
void carregar_produtos_txt(produto produtos[], int *qtd_produtos);


int main(){
    produto produtos[MAX_PRODUTOS] = {
    {1042, "Teclado Mecanico", "Perifericos", 249.90f, 12},
    {1007, "Mouse Sem Fio", "Perifericos", 119.50f, 31},
    {1078, "Monitor 24", "Monitores", 899.00f, 8},
    {1015, "Cabo HDMI", "Cabos", 39.90f, 55},
    {1091, "SSD 1TB", "Armazenamento", 449.00f, 14},
    {1033, "Webcam Full HD", "Video", 189.90f, 9},
    {1064, "Headset USB", "Audio", 159.90f, 23},
    {1021, "Hub USB", "Acessorios", 89.90f, 17},
    {1085, "Memoria 16GB", "Memoria", 279.00f, 26},
    {1056, "Suporte Notebook", "Acessorios", 79.90f, 35},
    {1103, "Fonte 650W", "Energia", 389.00f, 7},
    {1011, "Adaptador Bluetooth", "Acessorios", 54.90f, 42},
    {1071, "HD Externo 2TB", "Armazenamento", 529.90f, 11},
    {1048, "Microfone USB", "Audio", 299.00f, 6},
    {1097, "Notebook Stand Pro", "Acessorios", 139.90f, 19}
    };

    //== Aqui estão as declarações das copias do vetor de structs "produtos", para que cada algoritmo faça sua ordenação com os valores iniciais desorganizados.
    produto selection[MAX_PRODUTOS];
    produto insertion[MAX_PRODUTOS];
    produto bubble[MAX_PRODUTOS];
    produto merge[MAX_PRODUTOS];
    produto merge_preco[MAX_PRODUTOS];

    int qtd_produtos= 15;
    int opcao;
    int posicao;
    int ordenado_por_codigo = 0;
    int codigo_procurado;
    
    estatisticas est_selection, est_insertion, est_bubble, est_merge;

    resultadoBusca res_sequencial, res_binaria;

    do {
        menu();
        scanf("%d", &opcao);
        printf("\n");
        

        while ((c = getchar()) != '\n' && c != EOF); //Limpa o \n que fica no buffer após o enter p/escolha da opcao
        switch(opcao) {
            //===== (Opção 1 - Listagem de produtos) =====//  
            case 1:
                listar_produtos(produtos, &qtd_produtos);
                break;
            //===== (Opção 2 - Cadastro de produtos) =====//  
            case 2:
                cadastrar_produto(produtos, &qtd_produtos);
                ordenado_por_codigo = 0; 
                break;
            //===== (Opção 3 - Busca sequencial por codigo) =====//  
            case 3:
                printf("|== Busca sequencial por codigo ==|\n");
                printf("|Digite o codigo do produto que deseja encontrar: ");
                scanf("%d", &codigo_procurado);

                posicao = busca_sequencial_codigo(produtos, &qtd_produtos, codigo_procurado, &res_sequencial);
                
                if(posicao != -1){
                    printf("|Codigo encontrado na posicao >%d< \n\n", posicao);
                    printf("|Codigo: %d\n", produtos[posicao].codigo);
                    printf("|Nome: %s\n", produtos[posicao].nome);
                    printf("|Preco: %.2f\n", produtos[posicao].preco);
                    printf("|Estoque: %d\n\n", produtos[posicao].estoque);
                } else {
                    printf("|Codigo nao encontrado.\n");
                }

                break;
                
            //===== (Opção 4 - Busca sequencial por nome) =====//  
            case 4:
                char nome_procurado[60];
                printf("|== Busca sequencial por nome ==|\n");
                printf("|Digite o nome o produto que deseja encontrar: ");

                fgets(nome_procurado, sizeof(nome_procurado), stdin); 
                nome_procurado[strcspn(nome_procurado,"\n")] = '\0'; //Coloca o \0 no lugar do 'enter' digitado no fim da string
                

                posicao = busca_sequencial_nome(produtos, &qtd_produtos, nome_procurado);
                
                if(posicao != -1){
                    printf("|Nome encontrado na posicao >%d< \n", posicao);
                    printf("|Codigo: %d\n", produtos[posicao].codigo);
                    printf("|Nome: %s\n", produtos[posicao].nome);
                    printf("|Preco: %.2f\n", produtos[posicao].preco);
                    printf("|Estoque: %d\n\n", produtos[posicao].estoque);
                } else {
                    printf("|Nome nao encontrado. \n\n");
                }

                break;
            //===== (Opção 5 - Busca Binária) =====//  
            case 5:
                if(ordenado_por_codigo == 0){
                    printf("|Busca binaria indisponivel no momento. \n|Antes de realizar a busca binaria ordene o vetor por codigo. \n\n"); 
                } else {

                    printf("|Digite o codigo que deseja encontrar: ");
                    scanf("%d", &codigo_procurado);

                    printf("|Realizando a busca binaria... \n");

                    produto *vetor_aux = NULL;  //Ele vai passar a apontar para a região onde o vetor real começa, mas declara-se NULL para não acabar acessando uma região imprória.

                    if(ordenado_por_codigo == 1){
                        vetor_aux = selection;
                    } else if (ordenado_por_codigo == 2){
                        vetor_aux = insertion;
                    } else if (ordenado_por_codigo == 3){
                        vetor_aux = bubble;
                    } else if(ordenado_por_codigo == 4){
                        vetor_aux = merge;
                    }

                    posicao = busca_binaria_codigo(vetor_aux, &qtd_produtos, codigo_procurado, &res_binaria);

                    if(posicao != -1){
                        printf("|Produto encontrado na posicao >%d< \n", posicao);
                        printf("|Codigo: %d\n", vetor_aux[posicao].codigo);
                        printf("|Nome: %s\n", vetor_aux[posicao].nome);
                        printf("|Preco: %.2f\n", vetor_aux[posicao].preco);
                        printf("|Estoque: %d\n\n", vetor_aux[posicao].estoque);
                    } else {
                        printf("|Codigo nao encontrado. \n\n");
                    }
                }
                break;
            //===== (Opção 6 - Selection Sort) =====//
            case 6:
                copiar_vetor(selection, produtos, &qtd_produtos);
                printf("|Usando o Selection Sort para ordenar o vetor...\n");

                selection_sort(selection, &qtd_produtos, &est_selection);

                listar_produtos(selection, &qtd_produtos);
                ordenado_por_codigo = 1;
                break;
            //===== (Opção 7 - Insertion Sort) =====//
            case 7:
                copiar_vetor(insertion, produtos, &qtd_produtos);
                printf("|Usando o Insertion Sort para ordenar o vetor...\n");
                insertion_sort(insertion, &qtd_produtos, &est_insertion);

                listar_produtos(insertion, &qtd_produtos);
                ordenado_por_codigo = 2;

                break;
            //===== (Opção 8 - Bubble Sort) =====//
            case 8:
                copiar_vetor(bubble, produtos, &qtd_produtos);
                printf("|Usando o Bubble Sort para ordenar o vetor...\n");
                bubble_sort(bubble, &qtd_produtos, &est_bubble);

                listar_produtos(bubble, &qtd_produtos);
                ordenado_por_codigo = 3;

                break;
            //===== (Opção 9 - Merge Sort) =====// 
            case 9:
                copiar_vetor(merge, produtos, &qtd_produtos);
                printf("|Usando o Merge Sort para ordenar o vetor...\n");
                merge_sort_rec(merge, 0, qtd_produtos - 1, &est_merge);

                listar_produtos(merge, &qtd_produtos);
                ordenado_por_codigo = 4;

                break;
            //===== (Opção 10 - Ordenar por preco) =====//
            case 10:
                copiar_vetor(merge_preco, produtos, &qtd_produtos);
                printf("|Ordenando o vetor por preco... \n");

                merge_sort_preco(merge_preco, 0 , qtd_produtos-1);
                listar_produtos(merge_preco, &qtd_produtos);
                ordenado_por_codigo = 0; //Exigência - "Após ordenar por preço o vetor deixa de estar ordenado por código"

                break;
            //===== (Opção 11 - Estoque baixo) =====//
            case 11:

                int indice_alerta; 

                printf("|Listagem de produtos com baixo estoque: \n");
                printf("|Estoque maximo para alerta: ");
                scanf("%d", &indice_alerta);

                listar_estoque_baixo(produtos, &qtd_produtos, indice_alerta);

                break;
            //===== (Opção 12 - Comparar algoritmos de ordenação) =====//  
            case 12: {
                //Optei por não fazer essa opção dentro de uma função por precisar de muitos argumentos.
                printf("| %-10s | %-13s | %-13s |\n","ALGORITMO","COMPARACOES", "MOVIMENTACOES" );
                printf("|-------------------------------------\n");
                
                //Agora é necessário fazer o teste se os vetores já foram ordenados...
                if(est_selection.comparacoes > 0){
                    printf("| %-10s | %-13ld | %-13ld\n", "Selection", est_selection.comparacoes, est_selection.movimentacoes); 
                } else { //Se não estiver ordenado, vamos ordenar para obter os valores e depois simplesmente devolve-lo com os valores iniciais desordenados:
                    copiar_vetor(selection, produtos, &qtd_produtos);
                    selection_sort(selection, &qtd_produtos, &est_selection);
                    printf("| %-10s | %-13ld | %-13ld\n", "Selection", est_selection.comparacoes, est_selection.movimentacoes);
                    copiar_vetor(selection, produtos, &qtd_produtos); //Reinicia o vetor com valores desordenados
                }

                if(est_insertion.comparacoes > 0){
                    printf("| %-10s | %-13ld | %-13ld \n", "Insertion", est_insertion.comparacoes, est_insertion.movimentacoes); 
                } else {
                    copiar_vetor(insertion, produtos, &qtd_produtos);
                    insertion_sort(insertion, &qtd_produtos, &est_insertion);
                    printf("| %-10s | %-13ld | %-13ld \n", "Insertion", est_insertion.comparacoes, est_insertion.movimentacoes);
                    copiar_vetor(insertion, produtos, &qtd_produtos);
                }

                if(est_bubble.comparacoes > 0){
                    printf("| %-10s | %-13ld | %-13ld \n", "Bubble", est_bubble.comparacoes, est_bubble.movimentacoes); 
                } else {
                    copiar_vetor(bubble, produtos, &qtd_produtos);
                    bubble_sort(bubble, &qtd_produtos, &est_bubble);
                    printf("| %-10s | %-13ld | %-13ld \n", "Bubble", est_bubble.comparacoes, est_bubble.movimentacoes); 
                    copiar_vetor(bubble, produtos, &qtd_produtos);
                }

                if(est_merge.comparacoes > 0){
                    printf("| %-10s | %-13ld | %-13ld \n", "Merge", est_merge.comparacoes, est_merge.movimentacoes); 
                } else {
                    copiar_vetor(merge, produtos, &qtd_produtos);
                    merge_sort_rec(merge, 0, qtd_produtos - 1, &est_merge);
                    printf("| %-10s | %-13ld | %-13ld \n", "Merge", est_merge.comparacoes, est_merge.movimentacoes); 
                    copiar_vetor(merge, produtos, &qtd_produtos);
                }
                printf("\n");

                break;
            }    
            //===== (Opção 13 - Comparar algoritmos de busca) =====//  
            case 13: {
    
                printf("|Digite o codigo do produto para comparar as buscas: ");
                scanf("%d", &codigo_procurado);

                produto *vetor_aux = NULL;
                int pos_seq, pos_bin;

                pos_seq = busca_sequencial_codigo(produtos, &qtd_produtos, codigo_procurado, &res_sequencial);
                
                //Verifica se algum vetor já foi ordenado para realizar a busca binária
                if(ordenado_por_codigo == 1){
                    vetor_aux = selection;
                } else if(ordenado_por_codigo == 2){
                    vetor_aux = insertion;
                } else if(ordenado_por_codigo == 3){
                    vetor_aux = bubble;
                } else if(ordenado_por_codigo == 4){
                    vetor_aux = merge;
                } else { //Se não foi, vamos ordenar um temporariamente para usa-lo. 
                    copiar_vetor(merge, produtos, &qtd_produtos);
                    estatisticas est_temp; //Só porque a função merge exige esse parâmetro.
                    merge_sort_rec(merge, 0, qtd_produtos - 1, &est_temp);
                    vetor_aux = merge;
                }

                pos_bin = busca_binaria_codigo(vetor_aux, &qtd_produtos, codigo_procurado, &res_binaria);

                if (ordenado_por_codigo == 0) { //Restaura o vetor merge com os dados desorganizados iniciais.
                    copiar_vetor(merge, produtos, &qtd_produtos);
                }

                comparar_buscas(pos_seq, &res_sequencial, pos_bin, &res_binaria);
                
                break;
                }
            //===== (Opção 14 - Salvar produtos em arquivo.txt) =====//  
            case 14:
                char nome_arquivo[100];

                printf("Digite o nome do arquivo para salvar (ex: produtos.txt): ");
                fgets(nome_arquivo, sizeof(nome_arquivo), stdin);
                nome_arquivo[strcspn(nome_arquivo, "\n")] = '\0';

                salvar_produtos_txt(produtos, &qtd_produtos, nome_arquivo);

                break;
            case 15:
                
                carregar_produtos_txt(produtos, &qtd_produtos);
                // Garante que todos os vetores passem a ter a nova lista adicionada
                copiar_vetor(selection, produtos, &qtd_produtos);
                copiar_vetor(insertion, produtos, &qtd_produtos);
                copiar_vetor(bubble, produtos, &qtd_produtos);
                copiar_vetor(merge, produtos, &qtd_produtos);
                ordenado_por_codigo = 0; //Informa que ta desordenado novamente.

                break;
            default:
                if(opcao != 0){
                    printf("\n|Opcao invalida! Tente novamente.\n");
                }
                break;
        }
    } while (opcao != 0); 
    printf("|Sistema Finalizado. Ate logo! \n");
    return 0; 
}

void menu(void){
    printf("|=== Sistema de Catalogo de Produtos ===|\n");
    printf("|(1) --> Listar produtos\n");
    printf("|(2) --> Cadastrar produtos\n");
    printf("|--\t--\t--\t-- \n");
    printf("|(3) --> Busca sequencial por codigo\n");
    printf("|(4) --> Busca sequencial por nome\n");
    printf("|(5) --> Busca binaria por codigo\n");
    printf("|--\t--\t--\t-- \n");
    printf("|(6) --> Ordenar por codigo - Selection Sort\n");
    printf("|(7) --> Ordenar por codigo - Insertion Sort\n");
    printf("|(8) --> Ordenar por codigo - Bubble Sort\n");
    printf("|(9) --> Ordenar por codigo - Merge Sort\n");
    printf("|--\t--\t--\t-- \n");
    printf("|(10) --> Ordenar produtos por preco\n");
    printf("|(11) --> Exibir produtos com estoque baixo\n");
    printf("|--\t--\t--\t-- \n");
    printf("|(12) --> Comparar algoritmos de ordenacao\n");
    printf("|(13) --> Comparar metodos de busca \n");
    printf("|--\t--\t--\t-- \n");
    printf("|(14) --> Salvar produtos em arquivo.txt\n");
    printf("|(15) --> Carregar produtos externos\n");
    printf("|--\t--\t--\t-- \n");
    printf("|(0) --> Sair \n");
    printf("|Opcao: \n");
}

int cadastrar_produto(produto produtos[], int *qtd_produtos){ 
    if(*qtd_produtos>=MAX_PRODUTOS){
        printf("|[ERRO] Quantidade máxima de produtos atingida\n");
        return 0;
    }
    printf("|Iniciando cadastro de produto: \n");

    //== Região de cadastro do código ==// 
    int codigo_temp; 
    printf("|Digite o codigo do produto: ");
    scanf("%d", &codigo_temp);

    //procura se o código já foi inserido
    while(valida_codigo(codigo_temp, produtos, qtd_produtos)){ 
        printf("|Codigo já cadastrado, tente novamente:");
        scanf("%d", &codigo_temp);
    }
    produtos[*qtd_produtos].codigo = codigo_temp;
    printf("|Codigo cadastrado com sucesso\n"); 

    //== Região de cadastro do nome ==//
    while ((c = getchar()) != '\n' && c != EOF); //Limpa o \n que fica no buffer

    printf("|Digite o nome do produto: ");
    fgets(produtos[*qtd_produtos].nome, sizeof(produtos[*qtd_produtos].nome), stdin); 
    produtos[*qtd_produtos].nome[strcspn(produtos[*qtd_produtos].nome,"\n")] = '\0'; //Coloca o \0 no lugar do 'enter' digitado no fim da string
    printf("|Nome cadastrado.\n");

    //== Região de cadastro da categoria ==//
    printf("|Digite a categoria do produto: ");
    fgets(produtos[*qtd_produtos].categoria, sizeof(produtos[*qtd_produtos].categoria), stdin);
    produtos[*qtd_produtos].categoria[strcspn(produtos[*qtd_produtos].categoria, "\n")] = '\0';
    printf("|Categoria cadastrada.\n");

    //== Região de cadastro do preco ==//
    printf("|Digite o preco do produto: ");
    scanf("%f", &produtos[*qtd_produtos].preco);
    printf("|Preco cadastrado.\n");

    //== Região de cadastro do estoque ==//
    printf("|Qual e a quantidade do produto em estoque?: ");
    scanf("%d", &produtos[*qtd_produtos].estoque);
    printf("|Quantidade em estoque cadastrada.\n");

    (*qtd_produtos)++;
    printf("\n");

    return 1;
}

int valida_codigo(int codigo_temp ,produto produtos[], int *qtd_produtos) {
    // Vou comparar o código digitado com o código de cada produto já salvo
    for (int j = 0; j < *qtd_produtos; j++) {
        if (codigo_temp == produtos[j].codigo) {
            return 1; // encontrou um repetido
        } 
    }
    return 0;
}

void listar_produtos(produto produtos[], int *qtd_produtos){
    printf("| %-6s | %-22s | %-15s | %-10s | %-7s |\n", "CODIGO", "NOME", "CATEGORIA", "PRECO", "ESTOQUE");
    printf("|--------|------------------------|-----------------|------------|---------|\n");

    for (int i = 0; i < *qtd_produtos; i++) {
        printf("| %-6d | %-22s | %-15s | R$ %7.2f | %7d |\n",  //%- (valor) funciona como uma trava para a posição que as variáveis vão ser impressas na tela.  
               produtos[i].codigo, 
               produtos[i].nome,
               produtos[i].categoria,
               produtos[i].preco, 
               produtos[i].estoque);
    }
    printf("\n");
}

int busca_sequencial_codigo(produto produtos[], int *qtd_produtos, int codigo, resultadoBusca *res_sequencial){
    
    res_sequencial->comparacoes = 0;

    for(int i=0; i<*qtd_produtos; i++){
        res_sequencial->comparacoes++;
        if(codigo== produtos[i].codigo){
            return i;
        } 
    }
    //Se ocorrer a saida do laço sem retornar o indice, significa que o codigo não está no vetor. 
    return -1; 
}

int busca_sequencial_nome(produto produtos[], int *qtd_produtos, char nome[]){

    for(int i=0; i<*qtd_produtos; i++){
        if(compara_nome_minusculo(produtos[i].nome, nome)){
            return i; //Encontrou um igual 
        } 
    }
    return -1; //Nome não encontrado

}

int compara_nome_minusculo(char nome1[], char nome2[]){
    // Função auxiliar para comparar duas strings independentemente se maiúsculas/minúsculas
    int i = 0;
    while (nome1[i] != '\0' && nome2[i] != '\0') { //Verifica se a string já acabou. Enquanto não acaba, ele vai comparar se cada letra minuscula é diferente
        if (tolower(nome1[i]) != tolower(nome2[i])) {
            return 0; // São diferentes, portanto já retorna 0. 
        }
        i++;
    }
    // Se ambas terminaram juntas, e não são diferentes... elas são iguais
    if (nome1[i] == '\0' && nome2[i] == '\0') {
        return 1; // Iguais!
    }
    return 0; //Se as palavras forem semelhantes: "batata" e "batata doce"
}

int busca_binaria_codigo(produto produtos[], int *qtd_produtos, int codigo, resultadoBusca *res_binaria){

    res_binaria->comparacoes = 0;

    int inicio = 0;
    int fim = *qtd_produtos - 1; 

    while (inicio<=fim){
        int meio = (inicio+fim)/2;

        res_binaria->comparacoes++;
        if(produtos[meio].codigo == codigo){
            return meio;
        } else if(codigo > produtos[meio].codigo){
            inicio = meio + 1;
        } else { //Chegou ao fim... sem achar no vetor
            fim = meio-1;
        }
    }
    
    return -1;
}

//== Algoritmos de ordenação ==//
void selection_sort(produto selection[],int *qtd_produtos, estatisticas *est){

    est->comparacoes = 0;  //Esta forma de declarar é um atalho da forma tradicional: (*est).comparações = 0; 
    est->movimentacoes = 0;

    for (int i = 0; i < *qtd_produtos-1; i++) {

        int menor = i; // indice do menor em v[i..n-1]

        for (int j = i + 1; j < *qtd_produtos; j++) {

            est->comparacoes++; //Apenas comparacoes entre elementos do vetor

            if(selection[j].codigo < selection[menor].codigo){ 
                menor = j;
            }
        }
        // troca no final do passo
        if (menor != i) { //Aqui temos uma comparacao de controle...
            troca(&selection[i], &selection[menor]);  //& pois estou passando a struct inteira por ponteiro
            est->movimentacoes += 3; 
        }
    }
}

void insertion_sort(produto insertion[], int *qtd_produtos, estatisticas *est){

    est->comparacoes = 0;
    est->movimentacoes = 0;

    for (int i = 1; i < *qtd_produtos; i++) {
        produto x = insertion[i]; // Estou passando toda a struct do índice i pra x.
        est->movimentacoes++; //copiou o elemento para a chave, +1 comp. 
        int j = i - 1;

        while (j >= 0 && insertion[j].codigo > x.codigo) { //Compara o codigo do insertion com o codigo do produto x que guardamos, contudo desloca-se toda a struct para a direita...
            est->comparacoes++;
            insertion[j + 1] = insertion[j];
            j--;
            est->movimentacoes++;
            
        }
        //Quando o programa sai do while, existe uma ultima comparação que falhou, ou seja ela não vai ser incrementada por não entrar no while.
        //então adiciona-se ela aqui fora
        if (j >= 0) {
        est->comparacoes++; // Só incrementa se a comparação de produtos realmente acontecer
        }
        
        insertion[j + 1] = x; //Insere a toda a struct na lacuna
        est->movimentacoes++; 
    }
}

void bubble_sort(produto bubble[], int *qtd_produtos, estatisticas *est){

    est->comparacoes = 0; 
    est->movimentacoes = 0; 

    for (int i = 0; i < *qtd_produtos - 1; i++) {
        int trocou = 0; // Flag de controle

        for (int j = 0; j < *qtd_produtos -1 -i; j++) {
            // Compara elementos adjacentes
            est->comparacoes++;
            if (bubble[j].codigo > bubble[j + 1].codigo) {
                troca(&bubble[j], &bubble[j + 1]);
                est->movimentacoes += 3;
                trocou = 1; // Marca que uma troca aconteceu
            }
        }
        // Se nenhuma troca ocorreu nesta passada... vetor já ordenado. 
        if (!trocou) {
            break;
        }
    }
}

void merge_part(produto merge[], int inicio, int meio ,int fim, estatisticas *est) {

    int tam = fim - inicio + 1;

    produto *temp = (produto *) malloc(tam * sizeof(produto));
    
    int e = inicio;      // Indice da metade esquerda
    int d = meio + 1;    // Indice da metade direita
    int t = 0;           // Indice do vetor temporario

    // Compara os elementos das duas metades
    while (e <= meio && d <= fim) {
        est->comparacoes++;
        if (merge[e].codigo <= merge[d].codigo) {
            temp[t] = merge[e]; // Copia a struct inteira
            est->movimentacoes++;
            e++;
        } else {
            temp[t] = merge[d]; // Copia a struct inteira
            est->movimentacoes++;
            d++;
        }
        t++;
    }

    // Copia os elementos restantes da metade esquerda (se houver)
    while (e <= meio) {
        temp[t] = merge[e];
        est->movimentacoes++;
        e++;
        t++;
    }

    // Copia os elementos restantes da metade direita (se houver)
    while (d <= fim) {
        temp[t] = merge[d];
        est->movimentacoes++;
        d++;
        t++;
    }

    // Copia os elementos ordenados de volta para o vetor original
    for (t = 0, e = inicio; e <= fim; e++, t++) {
        merge[e] = temp[t];
        est->movimentacoes++;
    }

    free(temp); // Libera a memoria alocada para o vetor temporario
}

void merge_sort_rec(produto merge[], int inicio, int fim, estatisticas *est) {

    if (inicio < fim) {
        int meio = inicio + (fim - inicio)/2 ;

        // Dividindo - recursividade
        merge_sort_rec(merge, inicio, meio, est);
        merge_sort_rec(merge, meio + 1, fim, est);

        // Conquistando - intercalação
        merge_part(merge, inicio, meio, fim, est);
    }
}

void intercala_preco(produto merge_preco[], int inicio, int meio, int fim){ 
    int tam = fim - inicio + 1;

    produto *temp = (produto *) malloc(tam * sizeof(produto));
    
    int e = inicio;      // Indice da metade esquerda
    int d = meio + 1;    // Indice da metade direita
    int t = 0;           // Indice do vetor temporário

    // Compara os elementos das duas metades
    while (e <= meio && d <= fim) {
        if (merge_preco[e].preco <= merge_preco[d].preco) {
            temp[t] = merge_preco[e]; // Copia a struct inteira
            e++;
        } else {
            temp[t] = merge_preco[d]; // Copia a struct inteira
            d++;
        }
        t++;
    }

    // Copia os elementos restantes da metade esquerda (se houver)
    while (e <= meio) {
        temp[t] = merge_preco[e];
        e++;
        t++;
    }

    // Copia os elementos restantes da metade direita (se houver)
    while (d <= fim) {
        temp[t] = merge_preco[d];
        d++;
        t++;
    }

    // Copia os elementos ordenados de volta para o vetor original
    for (t = 0, e = inicio; e <= fim; e++, t++) {
        merge_preco[e] = temp[t];
    }

    free(temp); // Libera a memoria alocada para o vetor temporario
}

void merge_sort_preco(produto merge_preco[], int inicio, int fim ){
    if (inicio < fim) {
        int meio = inicio + (fim - inicio)/2 ;

        // Dividindo - recursividade
        merge_sort_preco(merge_preco, inicio, meio);
        merge_sort_preco(merge_preco, meio + 1, fim);

        // Conquistando - intercalação
        intercala_preco(merge_preco, inicio, meio, fim);
    }   
}

//== Funções que auxiliam as ordenações ==//
void troca(produto *a, produto *b) {
    produto aux = *a; // Guarda a struct 'a' completa na variável auxiliar
    *a = *b;          // Atribui a struct 'b' inteira para 'a'
    *b = aux;         // Copia a struct guardada na 'aux' para 'b'
}

void copiar_vetor(produto destino[], produto origem[], int *qtd_produtos) {
    for (int i = 0; i < *qtd_produtos; i++) {
        destino[i] = origem[i]; // Copia o p
    }
}

//========================================//

void comparar_buscas(int pos_seq, resultadoBusca *res_sequencial, int pos_bin, resultadoBusca *res_binaria){
    printf("\n=== COMPARAÇÃO DE BUSCAS ===\n");
    printf("| %-12s | %-10s | %-13s |\n", "TIPO BUSCA", "ENCONTRADO", "COMPARACOES");
    printf("|--------------|------------|---------------|\n");
    if(pos_seq != -1){
        printf("| %-12s | %-10s | %-13ld |  \n", "Sequencial","SIM", res_sequencial->comparacoes);
    } else {
        printf("| %-12s | %-10s | %-13ld | \n", "Sequencial","NAO", res_sequencial->comparacoes);
    }
    
    if(pos_bin != -1){
        printf("| %-12s | %-10s | %-13ld | \n", "Binaria", "SIM", res_binaria->comparacoes);
    } else {
        printf("| %-12s | %-10s | %-13ld | \n", "Binaria", "NAO", res_binaria->comparacoes);
    }

    printf("\n");
}

void listar_estoque_baixo(produto produtos[], int *qtd_produtos, int indice_alerta){

    int baixo_estoque = 0;

    printf("|Produtos com estoque abaixo de %d unidades: \n", indice_alerta);
    
    for(int i=0; i<*qtd_produtos; i++){
        if(produtos[i].estoque < indice_alerta){
            printf("| %-6d | %-18s | %-8d |\n", produtos[i].codigo, produtos[i].nome, produtos[i].estoque);
            baixo_estoque ++;
        }
    }
    printf("\n");
    
    //Baixo estoque funciona como um controlador... se não encontrar valores abaixo do indice, não há o que imprimir
    if(baixo_estoque == 0){
        printf("|Nenhum produto com baixo estoque. \n\n");
    }

}

//=========== Salvar e carregar para facilitar testes de ordenação -> Funciona com termos separados por ; (ponto e virgula como csv) =====// 
void salvar_produtos_txt(produto produtos[], int *qtd_produtos, const char *nome_arquivo) {
    FILE *file = fopen(nome_arquivo, "w");
    if (file == NULL) {
        printf("| Erro ao abrir o arquivo para salvar!\n");
        return;
    }

    // Grava a quantidade total na primeira linha para facilitar a leitura depois
    fprintf(file, "%d\n", *qtd_produtos);

    for (int i = 0; i < *qtd_produtos; i++) {
        // Salva tudo separado por ponto e vírgula em uma única linha, tipo csv 
        fprintf(file, "%d;%s;%s;%.2f;%d\n", 
                produtos[i].codigo, 
                produtos[i].nome, 
                produtos[i].categoria,
                produtos[i].preco, 
                produtos[i].estoque);
    }

    fclose(file);
    printf("| Produtos salvos com sucesso em '%s'!\n\n", nome_arquivo);
}

void carregar_produtos_txt(produto produtos[], int *qtd_produtos) {
    FILE *file = fopen("produtos.txt", "r");
    if (file == NULL){
        printf("|Arquivo não encontrado, verifique se ele está salvo como produtos.txt\n");

        return;
    }

    if (fscanf(file, "%d\n", qtd_produtos) != 1) {
        *qtd_produtos = 0;
        fclose(file);
        return;
    }

    for (int i = 0; i < *qtd_produtos; i++) {
        fscanf(file, "%d;%[^;];%[^;];%f;%d\n", // O %[^;] lê tudo até encontrar o ponto e vírgula ';'
               &produtos[i].codigo, 
               produtos[i].nome,
               produtos[i].categoria,
               &produtos[i].preco, 
               &produtos[i].estoque);
    }
    fclose(file);

    printf("|Arquivo importado com sucesso.\n\n ");
}