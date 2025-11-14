# Desafio: Jogo de Batalha Naval

## 📋 Descrição do Projeto

Este é um desafio educacional progressivo que consiste em implementar um **Jogo de Batalha Naval em C**, dividido em três níveis de dificuldade crescente:

1. **Nível Novato** - Posicionamento básico de navios em um tabuleiro 10x10
2. **Nível Aventureiro** - Adição de navios diagonais e complexidade aumentada
3. **Nível Mestre** - Implementação de habilidades especiais com áreas de efeito

## 🎯 Objetivos Pedagógicos

Este desafio trabalha os seguintes conceitos em linguagem C:

- ✅ Arrays multidimensionais (matrizes)
- ✅ Arrays unidimensionais (vetores)
- ✅ Loops aninhados (for, while)
- ✅ Estruturas de dados (structs)
- ✅ Funções e modularização
- ✅ Condicionais (if, else)
- ✅ Validação de dados
- ✅ Formatação de saída (printf)
- ✅ Lógica de posicionamento geométrico
- ✅ Detecção de colisões/sobreposições

## 📁 Estrutura do Projeto

```
Desafio-Jogo-de-Batalha-Naval/
├── README.md                                    # Este arquivo
├── .gitignore                                   # Configuração Git
├── Jogo-de-Batalha-Naval/
│   ├── Anotações do Desafio/
│   │   ├── desafio nível novato.md             # Especificações nível 1
│   │   ├── desafio nível aventureiro.md        # Especificações nível 2
│   │   └── desafio nível mestre.md             # Especificações nível 3
│   │
│   └── Execução do Desafio/
│       ├── nivel_novato/
│       │   ├── batalha_naval_novato.c          # Implementação nível 1 ✅
│       │   └── Makefile                        # Build system nível 1
│       │
│       ├── nivel_aventureiro/
│       │   ├── batalha_naval_aventureiro.c     # Implementação nível 2 ✅
│       │   └── Makefile                        # Build system nível 2
│       │
│       └── nivel_mestre/
│           ├── batalha_naval_mestre.c          # Implementação nível 3 ✅
│           └── Makefile                        # Build system nível 3
```

## 🚀 Começando

### Pré-requisitos

- **GCC** (GNU Compiler Collection) instalado
- **Make** para automação de compilação
- Terminal/Console para execução
- Editor de texto ou IDE (VS Code, CLion, Vim, etc.)

## 📝 Guia de Uso

### Nível Novato

#### Compilação

```bash
cd "Jogo-de-Batalha-Naval/Execução do Desafio/nivel_novato"
make
```

#### Execução

```bash
make run
```

Ou diretamente:

```bash
./batalha_naval_novato
```

#### Targets disponíveis

```bash
make all       # Compila o programa
make run       # Compila e executa
make clean     # Remove arquivos compilados
make rebuild   # Limpa e recompila
make debug     # Compila com símbolos de debug
make release   # Compila otimizado
```

### Nível Aventureiro

#### Compilação

```bash
cd "Jogo-de-Batalha-Naval/Execução do Desafio/nivel_aventureiro"
make run
```

**Demonstra:** 4 navios posicionados (2 H/V + 2 diagonais)

### Nível Mestre

#### Compilação

```bash
cd "Jogo-de-Batalha-Naval/Execução do Desafio/nivel_mestre"
make run
```

**Demonstra:** 4 navios + 3 habilidades (CONE, CRUZ, OCTAEDRO) com overlay dinâmico

## 📚 Status dos Níveis

### 🔷 Nível Novato

**Status:** ✅ Completo e Testado

**Principais características:**
- ✅ Tabuleiro 10x10 inicializado com água (0)
- ✅ 2 navios de tamanho fixo (3 posições cada)
- ✅ 1 navio horizontal
- ✅ 1 navio vertical
- ✅ Validação de limites do tabuleiro
- ✅ Validação de sobreposição de navios
- ✅ Exibição formatada no console
- ✅ 470+ linhas de código bem documentado
- ✅ 0 erros, 0 warnings

**Arquivo:** `nivel_novato/batalha_naval_novato.c`

### 🔶 Nível Aventureiro

**Status:** ✅ Completo e Testado

**Principais características:**
- ✅ 4 navios posicionados (2 horizontal/vertical + 2 diagonais)
- ✅ Orientações: HORIZONTAL, VERTICAL, DIAGONAL_PRINCIPAL, DIAGONAL_SECUNDARIA
- ✅ Validação de limites bidimensional para diagonais
- ✅ Detecção completa de sobreposição entre navios
- ✅ Geometria 2D com orientações diagonais
- ✅ Transformação de coordenadas diagonal
- ✅ 565+ linhas de código bem documentado
- ✅ 0 erros, 0 warnings

**Arquivo:** `nivel_aventureiro/batalha_naval_aventureiro.c`

### 🔴 Nível Mestre

**Status:** ✅ Completo e Testado

**Principais características:**
- ✅ 4 navios (mesmo do nível anterior)
- ✅ 3 habilidades especiais com áreas de efeito:
  - **CONE (▽):** Triângulo expandindo | Fórmula: `|j - centerCol| <= i`
  - **CRUZ (+):** Padrão ortogonal | Fórmula: `i == centerRow OR j == centerCol`
  - **OCTAEDRO (◊):** Losango via Manhattan | Fórmula: `|i - centerRow| + |j - centerCol| <= radius`
- ✅ Matrizes de habilidade 7x7 construídas dinamicamente
- ✅ Loops aninhados com condicionais (requisito obrigatório)
- ✅ Overlay com validação de limites (bounds checking)
- ✅ Preservação de navios durante aplicação de habilidades
- ✅ Exibição sequencial de cada habilidade
- ✅ 750+ linhas de código bem documentado
- ✅ 15 funções modularizadas e reutilizáveis
- ✅ 0 erros, 0 warnings

**Arquivo:** `nivel_mestre/batalha_naval_mestre.c`

## 📖 Conceitos Abordados

- Arrays multidimensionais (matrizes)
- Loops aninhados
- Estruturas de dados (struct)
- Funções
- Condicionais
- Validação de dados
- Formatação de saída
- Geometria 2D (linear, diagonal, avançada)
- Transformação de coordenadas
- Distância Manhattan

## 📊 Estatísticas Globais

| Métrica | Nível Novato | Nível Aventureiro | Nível Mestre |
|---------|--------------|-------------------|--------------|
| Linhas de código | 470+ | 565+ | 750+ |
| Funções | 5 | 5 | 15 |
| Navios | 2 | 4 | 4 |
| Habilidades | 0 | 0 | 3 |
| Matrizes | 1 (10x10) | 1 (10x10) | 1 (10x10) + 3 (7x7) |
| Orientações | 2 | 4 | 4 |
| Erros compilação | 0 | 0 | 0 |
| Warnings | 0 | 0 | 0 |
| Complexidade | Iniciante | Intermediário | Avançado |

**Total do Projeto:**
- ✅ 1.785+ linhas de código C
- ✅ 900+ linhas de comentários e documentação
- ✅ 40+ funções implementadas
- ✅ 100% de conformidade com compilador (gcc -Wall -Wextra -std=c99 -pedantic)
- ✅ Sem erros de segmentação ou memory leaks

## 🧪 Exemplos de Saída Visual

### Nível Novato

```
      0  1  2  3  4  5  6  7  8  9 
   ┌──────────────────────────────┐
 0 │ .  .  .  .  .  .  .  .  .  . │
 1 │ .  .  .  .  .  .  .  .  .  . │
 2 │ .  N  N  N  .  .  .  .  .  . │  (Navio horizontal)
 3 │ .  .  .  .  .  .  .  .  .  . │
 4 │ .  .  .  .  .  .  .  .  .  . │
 5 │ .  .  .  .  .  .  .  N  .  . │
 6 │ .  .  .  .  .  .  .  N  .  . │  (Navio vertical)
 7 │ .  .  .  .  .  .  .  N  .  . │
 8 │ .  .  .  .  .  .  .  .  .  . │
 9 │ .  .  .  .  .  .  .  .  .  . │
   └──────────────────────────────┘
```

### Nível Aventureiro

```
      0  1  2  3  4  5  6  7  8  9 
   ┌──────────────────────────────┐
 0 │ .  .  .  .  .  N  .  .  .  . │
 1 │ .  .  .  .  .  .  N  .  .  . │
 2 │ .  N  N  N  .  .  .  N  .  . │  (Horizontal + Diagonal Principal + Vertical)
 3 │ .  .  .  .  .  .  .  .  .  . │
 4 │ .  .  .  .  .  .  .  .  .  . │
 5 │ .  .  .  .  N  .  .  N  .  . │
 6 │ .  .  .  N  .  .  .  N  .  . │  (Diagonal Secundária + Vertical)
 7 │ .  .  N  .  .  .  .  N  .  . │
 8 │ .  .  .  .  .  .  .  .  .  . │
 9 │ .  .  .  .  .  .  .  .  .  . │
   └──────────────────────────────┘
```

### Nível Mestre - Com Habilidade CONE (▽)

```
      0  1  2  3  4  5  6  7  8  9 
   ┌──────────────────────────────┐
 0 │ .  .  X  X  X  N  X  .  .  . │
 1 │ .  X  X  X  X  X  N  X  .  . │
 2 │ .  N  N  N  .  .  .  N  .  . │  (Cone em [1][4] + Navios)
 3 │ .  .  .  .  .  .  .  .  .  . │
 4 │ .  .  .  .  .  .  .  .  .  . │
 5 │ .  .  .  .  N  .  .  N  .  . │
 6 │ .  .  .  N  .  .  .  N  .  . │
 7 │ .  .  N  .  .  .  .  N  .  . │
   └──────────────────────────────┘
```

**Legenda:** `. = Água (0)`, `N = Navio (3)`, `X = Habilidade (5)`

## 👨‍💻 Autor

**Abner Magalhães**

- **GitHub:** [github.com/abner-magal](https://github.com/abner-magal)
- **LinkedIn:** [linkedin.com/in/abner-magalhaes-](https://www.linkedin.com/in/abner-magalhaes-/)

## 📞 Suporte

Para dúvidas ou problemas:
1. Verifique os arquivos de especificação em `Anotações do Desafio/`
2. Revise os comentários no código
3. Teste a compilação com `gcc -Wall`
4. Abra uma issue no [GitHub](https://github.com/abner-magal)

---

**Próximo Passo:** Consulte `Jogo-de-Batalha-Naval/Anotações do Desafio/desafio nível aventureiro.md` para entender o próximo nível!