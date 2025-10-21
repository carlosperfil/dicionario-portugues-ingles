//AUXILIARES DA TABELA
//Gerador de hashes
unsigned long hash(const char *str) {
    unsigned long hash = 5381;  // Valor inicial
    int c;

    // Percorre cada caractere da string
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;  // hash * 33 + c
    }

    return hash;
}

////LISTAS
//pecorrer a lista e insere um novo no no final
void new_node( glossary* lista, glossary* novo_no){
    glossary* atual=lista;
    while(atual->prox!=NULL){
            atual= atual->prox;
    }
    atual->prox=novo_no;
}

//desalocar uma traducao existente
void delete_no(glossary* item) {
    if (item != NULL) {
        free(item->portugues);
        free(item->ingles);
        free(item);
    }
}
void replace_no(glossary** anterior_do_ant, glossary** atual){
    glossary* anterior=(*anterior_do_ant)->prox;
    anterior->prox=(*atual)->prox;
    (*atual)->prox=anterior;
    (*anterior_do_ant)->prox=*atual;
}

void delete_lista(glossary* lista){
    glossary *atual=lista, *aux=NULL;
    while(atual!=NULL){
        aux=atual;
        atual=atual->prox;
        free(aux);
    }
}

// Função para remover um nó específico da lista
int remover_no_da_lista(glossary** inicio, const char* palavra_pt, const char* palavra_en) {
    if (*inicio == NULL) return 0;
    
    glossary* atual = *inicio;
    glossary* anterior = NULL;
    
    // Procurar o nó a ser removido
    while (atual != NULL) {
        if (strcmp(atual->portugues, palavra_pt) == 0 && strcmp(atual->ingles, palavra_en) == 0) {
            // Encontrou o nó para remover
            if (anterior == NULL) {
                // É o primeiro nó da lista
                *inicio = atual->prox;
            } else {
                // Não é o primeiro nó
                anterior->prox = atual->prox;
            }
            delete_no(atual);
            return 1; // Sucesso
        }
        anterior = atual;
        atual = atual->prox;
    }
    return 0; // Não encontrou
}

void limparTela() {
    #if defined(_WIN32) || defined(_WIN64)
        system("cls");
    #elif defined(__linux__) || defined(__APPLE__)
        system("clear");
    #else
        printf("Nao foi possivel limpar a tela neste sistema.\n");
    #endif
}

// usada em testes de verifica�ao



void alerta(const char* message){
    printf("%s \n",message);
    system("pause");
}
//testes
void imprimir(glossary* item){
    if(item!=NULL){
        printf("\n%s  ::  %s\n",item->portugues,item->ingles);
    }else{
        printf("Traducao nao consta no banco de dados!");
    }
}

