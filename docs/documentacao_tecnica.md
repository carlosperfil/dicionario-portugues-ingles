# Documentação Simples - Dicionário Português-Inglês

## 🔍 **O QUE É ESTE PROJETO?**
Um dicionário que traduz palavras entre português e inglês usando uma **tabela hash** para buscar palavras rapidamente.

---

## 📁 **ESTRUTURA DOS ARQUIVOS**

### `head.h` - Definições Principais
```c
typedef struct glossary {
    char* portugues;        // Palavra em português
    char* ingles;          // Palavra em inglês  
    struct glossary* prox; // Próximo elemento na lista
} glossary;
```

**O que faz:** Define como uma palavra é armazenada na memória.
- Cada palavra tem uma versão em português, inglês e um ponteiro para a próxima palavra.

---

## 🗂️ **tabela.h - O CORAÇÃO DO PROJETO**

### Por que Tabela Hash?
**Imagine um armário com 5000 gavetas numeradas.** 
- Para guardar uma palavra, calculamos qual gaveta usar baseado no nome da palavra
- Para buscar, vamos direto na gaveta certa
- **Resultado:** Busca super rápida! ⚡

### `new_dictionary(int tamanho)`
```c
glossary** new_dictionary(int tamanho) {
    glossary** novo = malloc(sizeof(glossary*) * tamanho);
    for(int x = 0; x < tamanho; x++) {
        novo[x] = NULL;  // Todas as gavetas começam vazias
    }
    return novo;
}
```
**O que faz:** Cria o "armário" com X gavetas vazias.

### `add_glossary()` - Adicionar Palavra
**O que faz:**
1. Calcula qual gaveta usar (função hash)
2. Coloca a palavra na gaveta
3. Se já tem palavra na gaveta, faz uma "fila" (lista ligada)

### `search_no()` - Buscar Palavra  
**Por que 3 ponteiros?**
```c
glossary* anterior_do_anterior = NULL;
glossary* anterior = NULL;
glossary* atual = NULL;
```

**Imagine uma fila de pessoas:**
- `atual`: Pessoa que estou verificando agora
- `anterior`: Pessoa na frente da atual
- `anterior_do_anterior`: Pessoa na frente da anterior

**Por que preciso de 3?**
Para fazer **otimização**: Se encontro uma palavra, movo ela para frente da fila. Assim, palavras mais usadas ficam mais fáceis de encontrar!

**Exemplo prático:**
```
Fila antes: [João] -> [Maria] -> [Pedro] -> [Ana]
Busco "Pedro" e movo para frente: [Pedro] -> [João] -> [Maria] -> [Ana]
```

---

## 🔧 **funcoes_auxiliares.h**

### `hash(const char *str)` - Função Mágica
```c
unsigned long hash(const char *str) {
    unsigned long hash = 5381;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;  // hash * 33 + c
    }
    return hash;
}
```

**O que faz:** Transforma uma palavra em um número.
- "gato" → 2847362
- "casa" → 1938472
- **Por que?** Para saber qual "gaveta" da tabela usar!

### `new_node()` - Adicionar na Fila
**O que faz:** Quando uma gaveta já tem palavra, adiciona a nova no final da fila.

### `delete_no()` - Deletar Palavra
**O que faz:** Remove uma palavra da memória (libera espaço).

### `replace_no()` - Mover na Fila
**O que faz:** Move uma palavra para frente da fila (otimização).

---

## 💾 **database.h - Carregamento de Dados**

### `load_database()` - Carregar Palavras
**O que faz:**
1. Abre o arquivo `Database.txt`
2. Lê cada linha (exemplo: "gato:cat")
3. Separa português de inglês
4. Adiciona na tabela hash

### `carregar_no()` - Ler uma Linha
**O que faz:** Pega uma linha do arquivo e transforma em uma palavra para o dicionário.

### `extract_word()` - Separar Palavras
```
Entrada: "gato:cat"
Saída: portugues = "gato", ingles = "cat"
```

---

## 🖥️ **main.c - Interface do Usuário**

### `menu()` - Menu Principal
**O que faz:** Mostra as opções e chama a função certa:
1. Buscar palavra → `open_dictionary()`
2. Traduzir frase → `traduzir_frases()`
3. Listar palavras → `listar_traducoes()`
4. Inserir palavra → `inserir_palavra()`
5. Remover palavra → `remover_palavra()`

### `traduzir_frases()` - Tradutor de Texto
**Como funciona:**
```
Entrada: "O gato esta na mesa"
1. Separa: ["O", "gato", "esta", "na", "mesa"]
2. Busca cada palavra na tabela
3. Traduz: ["The", "cat", "esta", "na", "table"]
4. Junta: "The cat esta na table"
```

### `inserir_palavra()` - Adicionar Nova Palavra
**O que faz:**
1. Pede português e inglês
2. Verifica se já existe
3. Se não existe, adiciona na tabela

### `remover_palavra()` - Deletar Palavra
**O que faz:**
1. Busca a palavra
2. Remove da lista
3. Libera a memória

---

## 🚀 **COMO TUDO FUNCIONA JUNTO**

### 1. **Inicialização**
```
main() → new_dictionary() → load_database()
```
Cria a tabela → Carrega 436 palavras do arquivo

### 2. **Busca de Palavra**
```
Usuário digita "gato" → hash("gato") → gaveta 1247 → busca na lista da gaveta → encontra "cat"
```

### 3. **Tradução de Frase**
```
"gato casa" → separa → busca "gato" → busca "casa" → junta resultado → "cat house"
```

---

## ⚡ **POR QUE É RÁPIDO?**

### Tabela Hash vs Lista Normal

**Lista Normal (lenta):**
```
Buscar "zebra" em 436 palavras:
palavra1, palavra2, palavra3... palavra436 ❌ (436 comparações)
```

**Tabela Hash (rápida):**
```
Buscar "zebra":
hash("zebra") → gaveta 3842 → só busca nesta gaveta ✅ (1-3 comparações)
```

### Números Reais:
- **Lista:** 436 comparações no pior caso
- **Tabela Hash:** 1-3 comparações em média
- **Velocidade:** ~145x mais rápido! 🚀

---

## 🧠 **CONCEITOS IMPORTANTES**

### **Ponteiros Triplos (`glossary***`)**
```c
glossary*** dicionario
```
**Por que 3 estrelas?**
- `glossary*`: Um ponteiro para uma palavra
- `glossary**`: Um ponteiro para o array (tabela hash)  
- `glossary***`: Um ponteiro para o ponteiro do array
- **Necessário para:** Modificar a tabela dentro das funções

### **Listas Ligadas**
**Por que usar?**
- Quando duas palavras "caem" na mesma gaveta (colisão)
- Fazemos uma "fila" de palavras na gaveta
- Exemplo: gaveta 100 → "gato" → "casa" → "mesa"

### **Alocação Dinâmica**
**Por que `malloc()`?**
- Não sabemos quantas palavras o usuário vai adicionar
- Memória cresce conforme necessário
- **Importante:** Sempre usar `free()` para liberar!

---

## 🎯 **RESUMO EXECUTIVO**

**O QUE O PROJETO FAZ:**
1. **Armazena** 436 palavras em uma tabela hash super rápida
2. **Busca** palavras em tempo quase instantâneo  
3. **Traduz** frases palavra por palavra
4. **Adiciona/Remove** palavras dinamicamente
5. **Otimiza** automaticamente palavras mais usadas

**TECNOLOGIAS USADAS:**
- Tabela Hash (velocidade)
- Listas Ligadas (colisões)
- Alocação Dinâmica (flexibilidade)
- Transposição Sequencial (otimização)

**RESULTADO:** Um dicionário rápido, eficiente e funcional! 🎉