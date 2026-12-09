#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

int c; //Variável GLOBAL de organização para limpeza do buffer

typedef struct{
    int codigo;
    char nome[60];
    char categoria[30];
    float preco;
    int estoque;
} Produto;

typedef struct {
    int id;
    int codigo_produto;
    char nome_produto[60];
    char tipo; //’E’ = entrada, ’S’ = saida
    int quantidade;
} Movimentacao;

typedef struct No{
    Movimentacao dado;
    struct No *ant;
    struct No *prox;
} No;

typedef struct {
    No *inicio;
    No *fim;
} ListaMovimentacoes;

void menu();
int cadastrar_produto(Produto **produtos, int *qtd_produtos, int *capacidade);
int alocar_memoria(Produto **vetor, int qtd_produtos, int *capacidade);
int validar_codigo(Produto *produto, int pos_atual, int codigo_temp);

void listar_produtos(Produto *produtos, int qtd_produtos);

int busca_sequencial_codigo(Produto *produtos,int qtd_produtos ,int codigo_buscado);

void merge_sort_rec(Produto *produtos, int inicio, int fim);
void merge_part(Produto *produtos, int inicio, int meio, int fim);

int busca_binaria_codigo(Produto *produtos, int fim, int codigo_buscado);
void menu_movimentacoes(void);

No *criar_no(Movimentacao dado);
void registrar_movimentacao(ListaMovimentacoes *lista, Produto *produtos, int qtd_produtos, int *proximo_id);
void listar_mais_antiga(ListaMovimentacoes lista);
void listar_mais_recente(ListaMovimentacoes lista);
void listar_movimentacoes_produto(ListaMovimentacoes lista); 
void remover_movimentacao(ListaMovimentacoes *lista);
void liberar_memoria_total(ListaMovimentacoes *lista);

int main(){
    int opcao = 0;
    int quantidade = 4; //Quantidade de produtos inicial no produto.
    int capacidade = 5; //Capacidade total que o vetor tem no começo, aloca-se mais memória a medida que mais produtos são cadastrados...
    
    int codigo_temp;

    int ordenado = 0;
    int pos; //Variável para auxiliar as buscas. 


    ListaMovimentacoes lista_mov = {NULL, NULL};
    int proximo_id = 1; //Auxilia a função de cadastro de movimentações a saber qual será o próximo id de cadastro. 

    // Aloca os 5 espaços iniciais... 
    Produto *vetor_produtos = malloc(capacidade * sizeof(Produto));

    if (vetor_produtos == NULL) {
        printf("|ERRO| Falha na alocacao inicial.\n");
        return 1;
    }

    //Alguns produtos pré-cadastrados: 
    vetor_produtos[0] = (Produto){1, "Arroz Branco 5kg", "Alimentos", 26.90, 40};
    vetor_produtos[1] = (Produto){2, "Feijao Carioca 1kg", "Alimentos", 8.50, 55};
    vetor_produtos[2] = (Produto){3, "Cafe Torrado 500g", "Alimentos", 18.75, 25};
    vetor_produtos[3] = (Produto){4, "Leite Integral 1L", "Alimentos", 5.20, 60};

    do {
        menu();
        scanf("%d", &opcao);
        printf("\n\n");
        while ((c = getchar()) != '\n' && c != EOF); //Limpa o \n que fica no buffer após o enter p/escolha da opcao

        switch (opcao) {
            case 1: //== Cadastro de produtos ==// 
                cadastrar_produto(&vetor_produtos, &quantidade, &capacidade);
                ordenado = 0;
                break;

            case 2: //== Listagem de produtos ==// 
                listar_produtos(vetor_produtos, quantidade);
                break;


            case 3: //== Busca sequencial por código ==// 
                printf("|Digite o codigo do produto que deseja encontrar: ");
                scanf("%d", &codigo_temp);
                pos = (busca_sequencial_codigo(vetor_produtos, quantidade, codigo_temp));
                
                if(pos != -1){
                    printf("|Codigo encontrado na posicao >%d< \n\n", pos);
                    printf("|Codigo: %d\n", vetor_produtos[pos].codigo);
                    printf("|Nome: %s\n", vetor_produtos[pos].nome);
                    printf("|Preco: %.2f\n", vetor_produtos[pos].preco);
                    printf("|Estoque: %d\n\n", vetor_produtos[pos].estoque);
                } else {
                    printf("|Codigo nao encontrado.\n\n");
                }
                break;

            case 4: //== Busca binária por código ==// 

                if(quantidade == 0){ //Verifica se algum produto já foi cadastrado
                    printf("|A lista de produtos esta vazia.\n");
                    break;
                }

                if(ordenado != 1){ //Verifica se o vetor está ordenado
                    printf("|A busca binaria so pode ser realizada em um vetor ordenado.\n|Ordene o vetor e tente novamente.\n\n");
                    break;
                }

                printf("|Digite o codigo que gostaria de encontrar na busca binaria: ");
                scanf("%d", &codigo_temp);

                pos = busca_binaria_codigo(vetor_produtos, quantidade-1, codigo_temp);

                if(pos != -1){
                    printf("|Codigo encontrado na posicao >%d< \n\n", pos);
                    printf("|Codigo: %d\n", vetor_produtos[pos].codigo);
                    printf("|Nome: %s\n", vetor_produtos[pos].nome);
                    printf("|Preco: %.2f\n", vetor_produtos[pos].preco);
                    printf("|Estoque: %d\n\n", vetor_produtos[pos].estoque);
                } else {
                    printf("|Codigo nao encontrado.\n\n");
                }
                
                break;

            case 5: //== Ordenação pelo Merge Sort ==//
                printf("|Ordenando os produtos...\n\n");
                merge_sort_rec(vetor_produtos, 0, quantidade - 1);
                ordenado = 1;
                listar_produtos(vetor_produtos, quantidade);

                break;

            case 6:{ //== Movimentações no estoque ==//
            
                int op_mov;

                do {
                    menu_movimentacoes();
                    scanf("%d", &op_mov);
                    while ((c = getchar()) != '\n' && c != EOF);
                    printf("\n\n");

                    switch (op_mov) {
                        case 1:
                            registrar_movimentacao(&lista_mov, vetor_produtos, quantidade, &proximo_id);
                            break;
                        case 2:
                            listar_mais_antiga(lista_mov);
                            break;
                        case 3:
                            listar_mais_recente(lista_mov);
                            break;
                        case 4:
                            listar_movimentacoes_produto(lista_mov); 
                            break;
                        case 5:
                            remover_movimentacao(&lista_mov); //& porque lista_mov é uma struct... DENTRO dela é que estão os ponteiros.
                            break;

                        case 6: 
                            printf("|[ATENCAO!] Essa opcao limpara TOTALMENTE o historico de movimentacoes\n|Digite '1' para continuar.\n|ou\n|Qualquer numero para sair.\n");
                            int confirmacao;

                            scanf("%d", &confirmacao);
                            if(confirmacao != 1){
                                break;
                            }
                            liberar_memoria_total(&lista_mov);
                            break;
                        case 0:
                            printf("|Voltando ao menu principal...\n\n");
                            break;
                        default:
                            printf("|Opcao invalida!\n");
                            break;
                    }
                } while (op_mov != 0);
            }
                break;

            default:
                if(opcao != 0){
                    printf("\n|Opcao invalida! Tente novamente.\n\n");
                }
                break;
        }
    } while (opcao != 0);

    liberar_memoria_total(&lista_mov); //Vou liberar a lista de movimentações também, em caso do usuário fechar o programa sem usar a opção "liberar memória total". 
    free(vetor_produtos); // Libera a memória do vetor de produtos
    vetor_produtos = NULL;
    printf("|Desligando Sistema... Ate logo!\n");    

    return 0;
}

void menu(){
    printf("|=== Sistema de Catalogo de Produtos ===|\n");
    printf("|(1) --> Cadastrar produtos\n");
    printf("|(2) --> Listar Produtos\n");
    printf("|--\t--\t--\t-- \n");
    printf("|(3) --> Busca sequencial por codigo\n");
    printf("|(4) --> Busca binaria por codigo\n");
    printf("|(5) --> Ordenar produtos por codigo\n");
    printf("|--\t--\t--\t-- \n");
    printf("|(6) --> Movimentacoes do estoque\n");
    printf("|(0) --> Sair \n");
    printf("|Opcao: \n");
} 

int cadastrar_produto(Produto **produtos, int *qtd_produtos, int *capacidade) {

    if (!alocar_memoria(produtos, *qtd_produtos, capacidade)) {
        return 0; //Ocorreu alguma falha na alocação 
    }

    Produto *produto = *produtos;
    int pos_atual = *qtd_produtos;
    int codigo_temp;

    //=== Região para cadastro do código ===/
    printf("|Digite o codigo do produto: ");

    while ((scanf("%d", &codigo_temp) != 1 || validar_codigo(produto, pos_atual, codigo_temp))) {
        while ((c = getchar()) != '\n' && c != EOF);
        printf("|[ERRO] Codigo invalido ou ja existente. Digite novamente: ");
    }
    while ((c = getchar()) != '\n' && c != EOF); //Limpa o buffer. 
    produto[pos_atual].codigo = codigo_temp;
    printf("|Codigo cadastrado com sucesso.\n\n");
    
    //=== Região para cadastro do nome ===/

    printf("|Digite o nome do produto: ");
    fgets(produto[pos_atual].nome, sizeof(produto[pos_atual].nome), stdin); 
    produto[pos_atual].nome[strcspn(produto[pos_atual].nome,"\n")] = '\0';

    printf("|Nome cadastrado.\n\n");

    //=== Região para cadastro da categoria ===/
    printf("|Digite a categoria do produto: ");
    fgets(produto[pos_atual].categoria, sizeof(produto[pos_atual].categoria), stdin);
    produto[pos_atual].categoria[strcspn(produto[pos_atual].categoria,"\n")] = '\0';
    printf("|Categoria cadastrada.\n\n");

    //=== Região para cadastro do preço ===/
    printf("|Digite o preco do produto: ");
    scanf("%f", &produto[pos_atual].preco);
    printf("|Preco cadastrado.\n\n");

    //=== Região para cadastro do estoque ===/
    printf("|Digite a quantidade em estoque do produto: ");
    scanf("%d", &produto[pos_atual].estoque);
    printf("|Estoque cadastrado.\n\n");

    (*qtd_produtos)++; //Produto cadastrado +1. 

    return 1;
}

int alocar_memoria(Produto **vetor, int qtd_produtos, int *capacidade) {
    if (qtd_produtos < *capacidade) {
        return 1; // Ainda há espaço
    }

    int nova_capacidade = (*capacidade) * 2;
    Produto *temp = realloc(*vetor, nova_capacidade * sizeof(Produto));

    if (temp == NULL) {
        printf("|ERRO| Falha na alocacao de memoria.\n");
        return 0; 
    }

    *vetor = temp;
    *capacidade = nova_capacidade; // Atualiza a capacidade lá da main!
    return 1;
}

int validar_codigo(Produto *produto, int pos_atual, int codigo_temp){
    for(int i = 0; i < pos_atual; i++){
        if(produto[i].codigo == codigo_temp){
            return 1; //Código encontrado... tentar navamento. 
        }
    }
    return 0; //Código permitido
}

void listar_produtos(Produto *produtos, int qtd_produtos){

    if(qtd_produtos == 0){
        printf("|Nenhum produto cadastrado. ");
        return;
    }

    printf("| %-6s | %-22s | %-15s | %-10s | %-7s |\n", "CODIGO", "NOME", "CATEGORIA", "PRECO", "ESTOQUE");
    printf("|--------|------------------------|-----------------|------------|---------|\n");

    for (int i = 0; i < qtd_produtos; i++) {
        printf("| %-6d | %-22s | %-15s | R$ %7.2f | %7d |\n", 
               produtos[i].codigo, 
               produtos[i].nome,
               produtos[i].categoria,
               produtos[i].preco, 
               produtos[i].estoque);
    }
    printf("\n");
}

int busca_sequencial_codigo(Produto *produtos,int qtd_produtos, int codigo_buscado){

    for(int i=0; i<qtd_produtos; i++){
        if(produtos[i].codigo == codigo_buscado){
            return i; //Código encontrado na posição i; 
        }
    }
    return -1; // Código não encontrado...

}

void merge_sort_rec(Produto *produtos, int inicio, int fim){
    if(inicio<fim){
        int meio = inicio + (fim-inicio)/2; 

        merge_sort_rec(produtos, inicio, meio);
        merge_sort_rec(produtos, meio + 1, fim);
        merge_part(produtos, inicio, meio, fim);
    }
}

void merge_part(Produto *produtos, int inicio, int meio, int fim){
    int tamanho = fim - inicio + 1;

    //Aloca o vetor temporário.
    Produto *aux = malloc(tamanho * sizeof(Produto));
    if(aux == NULL){
        printf("|ERRO - Falha na alocação de memória do Merge Sort");
        return;
    }

    int e = inicio; //Percorre a primeira metade (esquerda)
    int d = meio + 1; // Percorre a segunda metade (direita)
    int t = 0; // Percorre o vetor temporário. 

    while (e <= meio && d <= fim) {
        if (produtos[e].codigo <= produtos[d].codigo) {
            aux[t++] = produtos[e++];
        } else {
            aux[t++] = produtos[d++];
        }
    }

    // Copia o resto da metade esquerda, se houver
    while (e <= meio) {
        aux[t++] = produtos[e++];
    }

    // Copia o resto da metade direita, se houver
    while (d <= fim) {
        aux[t++] = produtos[d++];
    }

    // Devolve os elementos ordenados do 'aux' para o 'vetor' original
    for (int idx = 0; idx < tamanho; idx++) {
        produtos[inicio + idx] = aux[idx];
    }

    // Libera a memória temporária deste passo
    free(aux);
    aux = NULL;
}

int busca_binaria_codigo(Produto *produtos, int fim, int codigo_buscado ){

    int inicio = 0;

    while (inicio <= fim) {
        int meio = inicio + (fim - inicio) / 2;

        if (codigo_buscado == produtos[meio].codigo) {
            return meio; // Valor encontrado na posição do meio
        }

        if (codigo_buscado < produtos[meio].codigo) {
            fim = meio - 1;
        } else {
            inicio = meio + 1;
        }
    }

    return -1; // Código não encontrado
}

void menu_movimentacoes(){
    printf("\n|=== Movimentacoes de Estoque ===|\n");
    printf("|(1) --> Registrar movimentacao (Entrada/Saida)\n");
    printf("|(2) --> Listar (Mais antiga -> Mais recente)\n");
    printf("|(3) --> Listar (Mais recente -> Mais antiga)\n");
    printf("|(4) --> Listar movimentacoes de um produto\n");
    printf("|(5) --> Remover movimentacao\n");
    printf("|(6) --> Remover todas as movimentacoes\n");
    printf("|(0) --> Voltar ao menu principal\n");
    printf("|Opcao: ");
}

No *criar_no(Movimentacao dado){
    
    No *novo = malloc(sizeof *novo); //Aloco um novo nó na Heap.
    if(novo == NULL){
        return NULL; //Erro de alocação na memória 
    }

    novo->dado = dado; //Passa todo o conteudo de movimentação para o novo->dado
    novo->ant = NULL;
    novo->prox = NULL;

    return novo;
}

void registrar_movimentacao(ListaMovimentacoes *lista, Produto *produtos, int qtd_produtos, int *proximo_id){
    if(qtd_produtos==0){
        printf("|Nenhum produto cadastrado ate o momento.\n\n");
        return;
    }

    Movimentacao nova_mov;

    printf("|Digite o codigo do produto que gostaria de movimentar: ");
    scanf("%d", &nova_mov.codigo_produto);
    printf("\n");
    int pos = busca_sequencial_codigo(produtos, qtd_produtos, nova_mov.codigo_produto);//Vou usar a sequencial porque não sei se já vai estar ordenado...
    if(pos == -1){
        printf("|[ERRO] O produto buscado nao esta cadastrado. \n\n");
        return;
    } else {
        printf("|Produto encontrado: \n");
        printf("|Nome: %s\n", produtos[pos].nome);
        printf("|Preco: %.2f\n", produtos[pos].preco);
        printf("|Estoque: %d\n\n", produtos[pos].estoque);
    }

    printf("|Que tipo de movimentacao gostaria de fazer?\n|Digite: \n|'E' -> Entrada\n|ou\n|'S' -> Saida \n");
    scanf(" %c", &nova_mov.tipo);
    nova_mov.tipo = toupper(nova_mov.tipo); // Transforma 'e' em 'E' e 's' em 'S'
    while ((c = getchar()) != '\n' && c != EOF); //Limpa o buffer;


    if(nova_mov.tipo != 'E' && nova_mov.tipo != 'S'){ //Testa se o usuario colocou S ou E
        printf("|[Erro] Entrada invalida - Digite a letra 'E' ou 'S'.\n\n");
        return;
    }

    printf("|Quantidade: ");
    scanf("%d", &nova_mov.quantidade);

    while(nova_mov.quantidade <= 0){ 
        printf("|[Erro] A quantidade deve ser maior que 0.\n|Digite novamente: ");
        scanf("%d", &nova_mov.quantidade);
    }

    if(nova_mov.tipo == 'S' && nova_mov.quantidade > produtos[pos].estoque) { //Verifica, em caso da escolha Saída, se o valor de retirada é maior do que existe no estoque.
        printf("|[ERRO] Estoque insuficiente! Quantidade disponivel: %d.\n\n", produtos[pos].estoque);
        return;
    }

    //Saindo dos testes, a movimentação está apta a ser cadastrada: 
    nova_mov.id = *proximo_id;

    strcpy(nova_mov.nome_produto, produtos[pos].nome); //Copio o nome do produto para ficar guardado nas movimentações (mais pra estética)

    No *novo_no = criar_no(nova_mov);
    if (novo_no == NULL) {
        printf("|ERRO: Falha ao alocar memoria para movimentacao.\n\n");
        return;
    }

    if(lista->inicio == NULL){ //Lista vazia então: 
        lista->inicio = novo_no; //adiciona-se a movimentação no início.  
        lista->fim = novo_no;  //Como só tem uma movimentação, então inicio e fim -> novo_no 
    } else { //Se não estiver vazia... já existem outras movimentações cadastradas
        novo_no->ant = lista->fim; //Então ligamos o ant do novo nó ao fim da lista (não vou mexer no próx do novo que a função "Criar_nó" já aponta ele pro NULL)
        lista->fim->prox = novo_no; //Fazemos o próx do fim apontar pro novo_no
        lista->fim = novo_no; //E por fim, passamos a referência do "FIM" pro novo_no, afinal ele vai ser a ultima movimentação da lista. 
    }

    if (nova_mov.tipo == 'E') { 
        produtos[pos].estoque += nova_mov.quantidade;
    } else {
        produtos[pos].estoque -= nova_mov.quantidade;
    }

    (*proximo_id)++;
    printf("|Movimentacao #%d registrada com sucesso! Novo estoque: %d\n\n", nova_mov.id, produtos[pos].estoque);
}

void listar_mais_antiga(ListaMovimentacoes lista){ //Passei por valor pois só vou ler sem modificar o inicio ou fim.
    No *atual = lista.inicio; 
    if(atual == NULL){
        printf("|[ERRO] Nenhuma movimentacao ocorreu ainda\n\n");
        return;
    }
    printf("|Listando da mais antiga para a mais recente: \n");
    while(atual != NULL){
        printf("|ID: #%d de Movimentacao\n", atual->dado.id);
        printf("|Codigo: %d\n", atual->dado.codigo_produto);
        printf("|Nome: %s\n", atual->dado.nome_produto);
        printf("|Tipo da movimentação: '%c'\n",atual->dado.tipo);
        printf("|Quantidade movimentada: '%d'\n\n", atual->dado.quantidade);

        atual = atual->prox;
    }
}

void listar_mais_recente(ListaMovimentacoes lista){ //Passei por valor pois só vou ler sem modificar o inicio ou fim.

    No *atual = lista.fim; 
    if(atual == NULL){
        printf("|[ERRO] Nenhuma movimentacao ocorreu ainda\n\n");
        return;
    }
    printf("|Listando da mais recente para a mais antiga: \n");
    while(atual != NULL){
        printf("|ID: #%d de Movimentacao \n", atual->dado.id);
        printf("|Codigo: %d\n", atual->dado.codigo_produto);
        printf("|Nome: %s\n", atual->dado.nome_produto);
        printf("|Tipo da movimentação: '%c'\n",atual->dado.tipo);
        printf("|Quantidade movimentada: '%d'\n\n", atual->dado.quantidade);

        atual = atual->ant;
    }
}

void listar_movimentacoes_produto(ListaMovimentacoes lista){
    No *atual = lista.inicio;

    int encontrado = 0;

    if(atual == NULL){
        printf("|[ERRO] Nenhuma movimentacao ocorreu ainda\n\n");
        return;
    }

    int codigo_buscado;
    printf("|Digite o codigo do produto que quer visualizar as movimentacoes: ");
    scanf("%d", &codigo_buscado);

    while(atual != NULL){
        if(atual->dado.codigo_produto == codigo_buscado){
            encontrado = 1;
            printf("|ID: #%d de Movimentacao \n", atual->dado.id);
            printf("|Codigo: %d\n", atual->dado.codigo_produto);
            printf("|Nome: %s\n", atual->dado.nome_produto);
            printf("|Tipo da movimentação: '%c'\n",atual->dado.tipo);
            printf("|Quantidade movimentada: '%d'\n\n", atual->dado.quantidade);
        }
        atual = atual->prox;
    }
    if(!encontrado){
        printf("|O produto nao teve movimentacoes. \n\n");
    }
}

void remover_movimentacao(ListaMovimentacoes *lista) {
    No *atual = lista->inicio; 
    if(atual == NULL){
        printf("|[ERRO] Nenhuma movimentacao ocorreu ainda\n\n");
        return;
    }

    int id_buscado;
    printf("|Digite o ID da movimentacao que gostaria de remover: ");
    scanf("%d", &id_buscado);

    //Encontra o id_buscado na lista.
    while (atual != NULL && atual->dado.id != id_buscado) {
        atual = atual->prox;
    }

    if (atual == NULL) {// Se chegou em NULL, o ID não foi cadastrado...
        printf("|[ERRO] Movimentacao #%d nao encontrada.\n\n", id_buscado);
        return;
    }

    // Ajusta o anterior : 
    if (atual->ant != NULL) { // Diferente de NULL, não é o primeiro
        atual->ant->prox = atual->prox;
    } else {
        lista->inicio = atual->prox; // Era o primeiro nó (ou o único)
    }

    // Ajusta o próximo: 
    if (atual->prox != NULL) {
        atual->prox->ant = atual->ant;
    } else {
        lista->fim = atual->ant; // Era o último nó (ou único)
    }

    free(atual); // Libera a memória do nó na Heap
    atual = NULL;
    printf("|Movimentacao #%d removida com sucesso!\n\n", id_buscado);
}

void liberar_memoria_total(ListaMovimentacoes *lista){

    No *atual = lista->inicio;

    while (atual != NULL) {
        atual = atual->prox;   // Salva o endereço do próximo nó antes de apagar o atual
        free(lista->inicio);   // Libera o nó atual
        lista->inicio = atual; // Avança o "início" da lista pro nó que está o atual no momento
    }

    lista->fim = NULL; // Garante que o ponteiro 'fim' também não fique com lixo
    printf("|Movimentacoes excluidas com sucesso. \n");
}

