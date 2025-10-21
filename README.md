# Dicionário Português-Inglês

Sistema de dicionário bilíngue desenvolvido em C com funcionalidades completas de tradução e gerenciamento de palavras.

## 🎯 Funcionalidades

### ✅ Funcionalidades Implementadas:
1. **Busca de palavras** - Tradução português ↔ inglês
2. **Tradução de frases** - Traduz textos completos
3. **Listagem do dicionário** - Visualiza todas as traduções em ordem alfabética
4. **Inserção de palavras** - Adiciona novos pares de tradução
5. **Remoção de palavras** - Remove traduções existentes
6. **Carregamento inicial** - 436 palavras pré-cadastradas

## 🛠️ Tecnologias Utilizadas

- **Linguagem:** C
- **Estrutura de Dados:** Tabela Hash com Listas Ligadas
- **Compilador:** GCC (MinGW)
- **Algoritmo de Hash:** djb2 hash function
- **Otimização:** Transposição sequencial para acesso frequente

## 📁 Estrutura do Projeto

```
dicionario-portugues-ingles-main/
├── main.c                  # Arquivo principal com menu e interface
├── head.h                  # Definições de estruturas e protótipos
├── tabela.h               # Implementação da tabela hash
├── database.h             # Funções de carregamento de dados
├── funcoes_auxiliares.h   # Funções auxiliares e utilitários
├── data/
│   └── Database.txt       # Base de dados com 436 palavras
├── output/
│   └── main.exe          # Executável compilado
└── docs/
    ├── documentacao_tecnica.md
    └── perguntas_professor.md
```

## 🚀 Como Executar

### Compilação:
```bash
cd "dicionario-portugues-ingles-main"
gcc -Wall -Wextra -g3 main.c -o output/main.exe
```

### Execução:
```bash
./output/main.exe
```

## 🎮 Menu Principal

```
==========BEM VINDO==========
1 - Abrir dicionario (buscar palavras)
2 - Traduzir frases
3 - Listar traducoes cadastradas
4 - Inserir nova palavra
5 - Remover palavra
6 - Sair
================================
```

## 📊 Características Técnicas

- **Tamanho da Tabela Hash:** 5000 índices
- **Função Hash:** djb2 (hash * 33 + c)
- **Tratamento de Colisões:** Listas ligadas
- **Otimização:** Transposição para elementos frequentemente acessados
- **Gerenciamento de Memória:** Alocação/desalocação dinâmica
- **Palavras Cadastradas:** 436 traduções básicas

## 🎯 Requisitos Atendidos

- ✅ Inserção de palavras
- ✅ Remoção de palavras
- ✅ Busca de palavras
- ✅ Exibição do dicionário
- ✅ Tradução de texto
- ✅ Carregamento inicial
- ✅ Estruturas dinâmicas
- ✅ Menu interativo
- ✅ Tratamento de erros

## 👨‍💻 Desenvolvido por

Projeto acadêmico desenvolvido como estudo de estruturas de dados e algoritmos.

---
*Última atualização: Outubro 2025*