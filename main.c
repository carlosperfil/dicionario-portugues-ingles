#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "head.h"

#include "funcoes_auxiliares.h"
#include "tabela.h"
#include "database.h"

// Funcao para traduzir frases
void traduzir_frases(glossary** dicionario) {
    char frase[256];
    char palavra[64];
    int i = 0, j = 0;
    int tipo;
    
    do {
        limparTela();
        printf("Qual tipo de traducao voce deseja:\n");
        printf("1 - Portugues para ingles\n");
        printf("2 - Ingles para portugues\n");
        printf("Opcao: ");
        
        if (scanf("%d", &tipo) != 1) {
            tipo = -1; // Valor invalido
        }
        
        // Limpar buffer
        while (getchar() != '\n');
        
        if (tipo != 1 && tipo != 2) {
            printf("Opcao invalida! Escolha 1 ou 2.\n");
            printf("Pressione Enter para continuar...");
            getchar();
        }
    } while (tipo != 1 && tipo != 2);
    
    limparTela();
    printf("=== TRADUTOR DE FRASES ===\n");
    if (tipo == 1) {
        printf("Modo: Portugues -> Ingles\n");
    } else {
        printf("Modo: Ingles -> Portugues\n");
    }
    printf("==========================\n");
    printf("Digite a frase para traduzir: ");
    
    fgets(frase, sizeof(frase), stdin);
    frase[strcspn(frase, "\n")] = '\0';
    
    printf("\nTraducao: ");
    i = 0;
    
    while (frase[i] != '\0') {
        // Pular espacos e pontuacoes
        if (isspace(frase[i]) || ispunct(frase[i])) {
            printf("%c", frase[i]);
            i++;
            continue;
        }
        
        // Extrair a palavra
        j = 0;
        while (frase[i] != '\0' && !isspace(frase[i]) && !ispunct(frase[i])) {
            palavra[j++] = frase[i++];
        }
        palavra[j] = '\0';
        
        // Buscar traducao
        glossary* no = search_no(&dicionario, palavra, tamanho_padrao, tipo);
        
        if (no != NULL) {
            if (tipo == 1) {
                printf("%s", no->ingles);
            } else {
                printf("%s", no->portugues);
            }
        } else {
            // Se não encontrar tradução, manter a palavra original
            printf("%s", palavra);
        }
    }
    
    printf("\n\nPressione Enter para continuar...");
    getchar();
}

// Função para listar traduções cadastradas
void listar_traducoes(glossary** dicionario) {
    int contador = 0;
    int tipo;
    
    do {
        limparTela();
        printf("Qual listagem voce deseja ver:\n");
        printf("1 - Portugues para ingles\n");
        printf("2 - Ingles para portugues\n");
        printf("Opcao: ");
        
        if (scanf("%d", &tipo) != 1) {
            tipo = -1; // Valor inválido
        }
        
        // Limpar buffer
        while (getchar() != '\n');
        
        if (tipo != 1 && tipo != 2) {
            printf("Opcao invalida! Escolha 1 ou 2.\n");
            printf("Pressione Enter para continuar...");
            getchar();
        }
    } while (tipo != 1 && tipo != 2);
    
    limparTela();
    printf("===== LISTAGEM DE TRADUCOES =====\n\n");
    
    for (int i = 0; i < tamanho_padrao; i++) {
        glossary* atual = dicionario[i];
        
        while (atual != NULL) {
            if (tipo == 1) {
                printf("%s: %s\n", atual->portugues, atual->ingles);
            } else {
                printf("%s: %s\n", atual->ingles, atual->portugues);
            }
            
            atual = atual->prox;
            contador++;
            
            // Mostrar em páginas de 20 itens
            if (contador % 20 == 0) {
                printf("\nPressione Enter para continuar...");
                getchar();
                limparTela();
                printf("===== LISTAGEM DE TRADUCOES (continuacao) =====\n\n");
            }
        }
    }
    
    if (contador == 0) {
        printf("Nenhuma traducao encontrada.\n");
    } else {
        printf("\nTotal de traducoes: %d\n", contador);
    }
    
    printf("\nPressione Enter para voltar ao menu...");
    getchar();
}

void menu(glossary*** dicionario){
    int op = 0;
    int primeira_vez = 1;
    
    do{
        limparTela();
        printf("==========BEM VINDO==========\n");
        printf("Escolha o numero referente a opcao desejada:\n");
        printf("1 - Abrir dicionario (buscar palavras)\n");
        printf("2 - Traduzir frases\n");
        printf("3 - Listar traducoes cadastradas\n");
        printf("4 - Inserir nova palavra\n");
        printf("5 - Remover palavra\n");
        printf("6 - Sair\n");
        printf("================================\n");
        
        if (!primeira_vez) {
            printf("Atencao: escolha somente o numero referente a opcao!\n");
        }
        
        printf("Opcao: ");
        
        if (scanf("%d", &op) != 1) {
            // Se não conseguir ler um inteiro, limpa o buffer
            while (getchar() != '\n');
            op = 0;
        }
        
        primeira_vez = 0;

        switch (op) {
        case 1:
            open_dictionary(*dicionario);
            break;
        case 2:
            traduzir_frases(*dicionario);
            break;
        case 3:
            listar_traducoes(*dicionario);
            break;
        case 4:
            inserir_palavra(*dicionario);
            break;
        case 5:
            remover_palavra(*dicionario);
            break;
        case 6:
            delete_dictionary(*dicionario,tamanho_padrao);
            printf("Obrigado por usar o dicionario!\n");
            exit(0);
            break;
        default:
            printf("\nOpcao invalida! Por favor, escolha uma opcao de 1 a 6.\n");
            printf("Pressione Enter para continuar...");
            while (getchar() != '\n'); // Limpar buffer
            getchar(); // Aguardar Enter
            break;
        }
    } while(op != 6);
}

int main(){
    glossary** dicionario = new_dictionary(tamanho_padrao);

    load_database(dicionario,tamanho_padrao,standard_translation);
    menu(&dicionario);
    return 0;
}

void open_dictionary(glossary** dicionario) {
    int tipo = -1;
    int op = 0;
    char buffer[64];

    // Selecao do tipo de traducao
    do {
        limparTela();
        printf("Qual tipo de traducao voce deseja:\n");
        printf("1 - Portugues para ingles\n");
        printf("2 - Ingles para portugues\n");
        printf("Opcao: ");
        
        if (scanf("%d", &tipo) != 1) {
            tipo = -1; // Valor inválido
        }
        
        // Limpar buffer
        while (getchar() != '\n');
        
        if (tipo != 1 && tipo != 2) {
            printf("Opcao invalida! Escolha 1 ou 2.\n");
            printf("Pressione Enter para continuar...");
            getchar();
        }
    } while (tipo != 1 && tipo != 2);
 
    do {
        limparTela();
        printf("=== DICIONARIO ===\n");
        if (tipo == 1) {
            printf("Modo: Portugues -> Ingles\n");
        } else {
            printf("Modo: Ingles -> Portugues\n");
        }
        printf("==================\n");
        printf("Insira a palavra: ");
        
        fgets(buffer, sizeof(buffer), stdin);
        buffer[strcspn(buffer, "\n")] = '\0'; 

        glossary* no = search_no(&dicionario, buffer, tamanho_padrao, tipo);

        if (no != NULL) {
            if (tipo == 1) {
                printf("\nA traducao de '%s' e '%s'.\n", buffer, no->ingles);
            } else {
                printf("\nA traducao de '%s' e '%s'.\n", buffer, no->portugues);
            }
        } else {
            printf("\nPalavra nao cadastrada!\n");
        }

        do {
            printf("\nNova busca? (1 - sim, 2 - nao): ");
            if (scanf("%d", &op) != 1) {
                op = 0; // Valor inválido
            }
            
            // Limpar buffer
            while (getchar() != '\n');
            
            if (op != 1 && op != 2) {
                printf("Opcao invalida! Digite 1 ou 2.\n");
            }
        } while (op != 1 && op != 2);

    } while (op != 2);
}

// Função para inserir nova palavra no dicionário
void inserir_palavra(glossary** dicionario) {
    char palavra_pt[64], palavra_en[64];
    
    limparTela();
    printf("=== INSERIR NOVA PALAVRA ===\n");
    printf("=============================\n");
    
    // Limpar buffer antes de ler strings
    while (getchar() != '\n');
    
    printf("Digite a palavra em portugues: ");
    fgets(palavra_pt, sizeof(palavra_pt), stdin);
    palavra_pt[strcspn(palavra_pt, "\n")] = '\0';
    
    printf("Digite a palavra em ingles: ");
    fgets(palavra_en, sizeof(palavra_en), stdin);
    palavra_en[strcspn(palavra_en, "\n")] = '\0';
    
    // Verificar se as palavras não estão vazias
    if (strlen(palavra_pt) == 0 || strlen(palavra_en) == 0) {
        printf("\nErro: As palavras nao podem estar vazias!\n");
        printf("Pressione Enter para continuar...");
        getchar();
        return;
    }
    
    // Verificar se a tradução já existe (português para inglês)
    glossary* no_existente = search_no(&dicionario, palavra_pt, tamanho_padrao, 1);
    if (no_existente != NULL) {
        printf("\nA palavra '%s' ja existe no dicionario!\n", palavra_pt);
        printf("Traducao atual: %s -> %s\n", palavra_pt, no_existente->ingles);
        printf("Pressione Enter para continuar...");
        getchar();
        return;
    }
    
    // Alocar memória para as novas palavras
    char* nova_pt = (char*)malloc(strlen(palavra_pt) + 1);
    char* nova_en = (char*)malloc(strlen(palavra_en) + 1);
    
    if (nova_pt == NULL || nova_en == NULL) {
        printf("\nErro: Falha ao alocar memoria!\n");
        if (nova_pt) free(nova_pt);
        if (nova_en) free(nova_en);
        printf("Pressione Enter para continuar...");
        getchar();
        return;
    }
    
    strcpy(nova_pt, palavra_pt);
    strcpy(nova_en, palavra_en);
    
    // Criar novo nó de tradução
    glossary* nova_traducao = new_translate(nova_pt, nova_en);
    
    if (nova_traducao == NULL) {
        printf("\nErro: Falha ao criar nova traducao!\n");
        free(nova_pt);
        free(nova_en);
        printf("Pressione Enter para continuar...");
        getchar();
        return;
    }
    
    // Adicionar ao dicionário
    if (add_glossary(nova_traducao, dicionario, 1, tamanho_padrao) == 0) {
        printf("\nPalavra inserida com sucesso!\n");
        printf("%s -> %s\n", palavra_pt, palavra_en);
    } else {
        printf("\nErro ao inserir a palavra no dicionario!\n");
        delete_no(nova_traducao);
    }
    
    printf("\nPressione Enter para continuar...");
    getchar();
}

// Função para remover palavra do dicionário
void remover_palavra(glossary** dicionario) {
    char palavra_busca[64];
    int tipo = -1;
    int op = 0;
    
    // Selecionar tipo de busca
    do {
        limparTela();
        printf("=== REMOVER PALAVRA ===\n");
        printf("Qual palavra voce deseja remover:\n");
        printf("1 - Buscar por palavra em portugues\n");
        printf("2 - Buscar por palavra em ingles\n");
        printf("Opcao: ");
        
        if (scanf("%d", &tipo) != 1) {
            tipo = -1;
        }
        
        while (getchar() != '\n');
        
        if (tipo != 1 && tipo != 2) {
            printf("Opcao invalida! Escolha 1 ou 2.\n");
            printf("Pressione Enter para continuar...");
            getchar();
        }
    } while (tipo != 1 && tipo != 2);
    
    limparTela();
    printf("=== REMOVER PALAVRA ===\n");
    if (tipo == 1) {
        printf("Modo: Buscar por Portugues\n");
    } else {
        printf("Modo: Buscar por Ingles\n");
    }
    printf("========================\n");
    printf("Digite a palavra para remover: ");
    
    fgets(palavra_busca, sizeof(palavra_busca), stdin);
    palavra_busca[strcspn(palavra_busca, "\n")] = '\0';
    
    // Buscar a palavra
    glossary* no_encontrado = search_no(&dicionario, palavra_busca, tamanho_padrao, tipo);
    
    if (no_encontrado == NULL) {
        printf("\nPalavra nao encontrada no dicionario!\n");
        printf("Pressione Enter para continuar...");
        getchar();
        return;
    }
    
    // Mostrar a tradução encontrada e confirmar remoção
    printf("\nTraducao encontrada:\n");
    printf("Portugues: %s\n", no_encontrado->portugues);
    printf("Ingles: %s\n", no_encontrado->ingles);
    
    do {
        printf("\nDeseja realmente remover esta traducao? (1 - sim, 2 - nao): ");
        if (scanf("%d", &op) != 1) {
            op = 0;
        }
        
        while (getchar() != '\n');
        
        if (op != 1 && op != 2) {
            printf("Opcao invalida! Digite 1 ou 2.\n");
        }
    } while (op != 1 && op != 2);
    
    if (op == 1) {
        // Calcular o índice da tabela hash
        unsigned long chave;
        if (tipo == 1) {
            chave = hash(no_encontrado->portugues) % tamanho_padrao;
        } else {
            chave = hash(no_encontrado->ingles) % tamanho_padrao;
        }
        
        // Remover da lista
        if (remover_no_da_lista(&dicionario[chave], no_encontrado->portugues, no_encontrado->ingles)) {
            printf("\nPalavra removida com sucesso!\n");
        } else {
            printf("\nErro ao remover a palavra!\n");
        }
    } else {
        printf("\nOperacao cancelada.\n");
    }
    
    printf("Pressione Enter para continuar...");
    getchar();
}
