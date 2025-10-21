
//funcao para criar uma nova tabela
glossary** new_dictionary(int tamanho){
        if(tamanho==0){
        alerta("dicionario nao pode ter o tamanho 0 Tx000");
        return NULL;
    }
    //////////////////////////////////////////////////////////////
    glossary** novo= (glossary**)malloc(sizeof(glossary*)*tamanho);

    if(novo==NULL){
        alerta("Ocorreu um erro ao criar o dicionario Tx001");
        return NULL;
    }else{
        for(int x=0;x<tamanho;x++){//loop para limpar o lixo das variaveis das estruturas
            novo[x]=NULL;
        }
        return novo;
    }
}

//criar novo nodo de traducao
glossary* new_translate(char* portugues,char* ingles) {

    if (portugues == NULL || ingles == NULL) {
        alerta("Erro de parametro Tx002");
        return NULL;
    }
    /////////////////////////////////////////////////////////////
    glossary* nova_traducao = (glossary*)malloc(sizeof(glossary));

    if (nova_traducao == NULL) {
        alerta("Erro ao alocar memoria para nova traducao Tx003");
        return NULL;
    }

    nova_traducao->portugues = portugues;
    nova_traducao->ingles = ingles;
    nova_traducao->prox = NULL;

    return nova_traducao;
}

//inserir nova traducao na tabela
int add_glossary(glossary* novo_par, glossary** dicionario, const int tipo_de_traducao, const int dicionario_t){
    if(dicionario_t==0){
        alerta("dicionario nao pode ter o tamanho 0 Tx004");
        return 1;
    }
    if(novo_par==NULL||dicionario==NULL){
        alerta("Erro de parametro Tx005");
        return 1;
    }
    //variaveis a serem usadas
    //glossary** dicionario=*d;//usada para facilitar a implementa�ao
    unsigned long chave=
    (tipo_de_traducao==1)?
        hash(novo_par->portugues)%dicionario_t:
        hash(novo_par->ingles)%dicionario_t;//1:portugues, 0:ingles

    //gerenciar a lista no indice de dicionario[chave]
    if(dicionario[chave]!=NULL){
            new_node(dicionario[chave],novo_par);
    }else{
        dicionario[chave]=novo_par;
    }
    return 0;
}

glossary* search_no(glossary*** dicionario, const char* world, const int d_size, const int tipo ){

    //verifica�oes
    if(*dicionario==NULL || world == NULL){
        alerta("Erro de parametro Tx006");
        return NULL;
    }
    if(d_size==0){
        alerta("dicionario nao pode ter o tamanho 0 Tx007");
        return NULL;
    }
    //variaveis
    unsigned long chave= hash(world)%d_size;
    glossary** d=*dicionario;
    glossary* anterior=NULL;
    glossary* anterior_do_anterior=NULL;
    glossary* atual=d[chave];

    //o tipo vai definir a busca
    //O while vai mover o ponteiro ate encontrar o no com a palavra correspondente, caso n�o encontre 'atual' sera nulo
    ////////////////////////////////////////////////////////
   if(tipo==1){
    while(atual!=NULL && strcmp(world,atual->portugues)!=0){
          anterior_do_anterior=anterior;
          anterior=atual;
          atual=atual->prox;
    }
   }else{
           while(atual!=NULL && strcmp(world,atual->ingles)!=0){
          anterior_do_anterior=anterior;
          anterior=atual;
          atual=atual->prox;
    }
   }

    if(atual==NULL)return NULL;//Caso atual seja NULL, ou o valor buscado nao existe, ou nao existe lista

    if(anterior==NULL)return atual;//se o primeiro elemento da lista for o que esta sendo buscado nao tem necessidade de trocar, entao so retorna esse no

    if(anterior_do_anterior==NULL){//Se o valor estiver no segundo elemento so sera necessario trocar o primeiro com o segundo nao precisando chamar a fun�ao 'replace_no'
        anterior->prox=atual->prox;
        atual->prox=anterior;
        d[chave]=atual;// aqui a fun�ao acessa diretamente o endere�o e altera seu valor
        return atual;
    }else{
      replace_no(&anterior_do_anterior,&atual);
      return atual;
    }
}

int delete_dictionary(glossary** dicionario, int tamanho){
    //verifica�oes
    if(tamanho==0){
        alerta("dicionario nao pode ter o tamanho 0 Tx008");
        return 1;
    }
    if(dicionario==NULL){
            alerta("erro de parametro Tx009");
            return 1;
    }
    //////////////////////////////////////////////////////
    for(int x=0;x<tamanho;x++){
        if(dicionario[x]!=NULL)delete_lista(dicionario[x]);
    }
    free(dicionario);

    return 0;
}

void load_database(glossary** dicionario, int d_size, int tipo){

    FILE *arquivo = fopen(data_path,"r");
    if(arquivo==NULL){
        alerta("Erro no carregamento do arquivo Tx010");
        return;
    }
    int qtd_elementos=counter_data(arquivo);//conta quantos elementos existem no arquivo
    if(qtd_elementos==-1)return;
    for(int x=0; x<qtd_elementos;x++){
        glossary* novo = carregar_no(arquivo);
        if (novo == NULL) continue;

        // Insere o registro conforme o tipo (comportamento existente)
        add_glossary(novo, dicionario, tipo, d_size);

        // Criar e inserir uma duplicata do registro para indexar por inglês (EN -> PT)
        // Duplicamos as strings para que cada nó tenha sua própria memória
        char* pt_copy = (char*)malloc(strlen(novo->portugues) + 1);
        char* en_copy = (char*)malloc(strlen(novo->ingles) + 1);
        if (pt_copy == NULL || en_copy == NULL) {
            if (pt_copy) free(pt_copy);
            if (en_copy) free(en_copy);
            // se falhar na alocacao das copias, pula a criacao da duplicata
            continue;
        }
        strcpy(pt_copy, novo->portugues);
        strcpy(en_copy, novo->ingles);

        // Criar nodo duplicado (mesma ordem: portugues, ingles)
        glossary* duplicate = new_translate(pt_copy, en_copy);
        if (duplicate != NULL) {
            // Inserir usando tipo 0 (hash por 'ingles') para permitir buscas Inglês->Português
            add_glossary(duplicate, dicionario, 0, d_size);
        } else {
            free(pt_copy);
            free(en_copy);
        }
    }
    fclose(arquivo);
}
