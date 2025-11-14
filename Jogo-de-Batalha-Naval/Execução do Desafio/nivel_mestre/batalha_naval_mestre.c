/*
 * =====================================================================
 * BATALHA NAVAL - NÍVEL MESTRE
 * =====================================================================
 * 
 * Objetivo: Implementar habilidades especiais com áreas de efeito
 *           geométricas distintas: Cone, Cruz e Octaedro.
 *           Mantém 4 navios do nível anterior e adiciona visualização
 *           dinâmica das áreas de efeito usando matrizes de habilidade.
 * 
 * Autor: Desafio Jogo de Batalha Naval
 * Data: Novembro 2025
 * 
 * =====================================================================
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* =====================================================================
 * CONSTANTES E DEFINIÇÕES
 * ===================================================================== */

#define TAMANHO_TABULEIRO 10      /* Tamanho do tabuleiro (10x10) */
#define TAMANHO_NAVIO 3           /* Cada navio ocupa 3 posições */
#define AGUA 0                    /* Representação de água no tabuleiro */
#define NAVIO 3                   /* Representação de navio no tabuleiro */
#define HABILIDADE 5              /* Representação de área afetada por habilidade */

/* Orientações dos navios */
#define HORIZONTAL 0              /* Orientação: horizontal (→) */
#define VERTICAL 1                /* Orientação: vertical (↓) */
#define DIAGONAL_PRINCIPAL 2      /* Orientação: diagonal principal (↘) */
#define DIAGONAL_SECUNDARIA 3     /* Orientação: diagonal secundária (↙) */

/* Tipos de habilidades */
#define CONE 0                    /* Tipo: Cone (▽ triangular) */
#define CRUZ 1                    /* Tipo: Cruz (+ ortogonal) */
#define OCTAEDRO 2                /* Tipo: Octaedro (◊ diamante) */

/* Tamanho das matrizes de habilidade */
#define TAMANHO_MATRIZ_HAB 7      /* Matriz 7x7 para habilidades */

/* =====================================================================
 * ESTRUTURAS DE DADOS
 * ===================================================================== */

/**
 * Estrutura que representa um navio
 * @param linha: posição inicial em linhas (0-9)
 * @param coluna: posição inicial em colunas (0-9)
 * @param tamanho: número de posições que o navio ocupa
 * @param orientacao: HORIZONTAL, VERTICAL, DIAGONAL_PRINCIPAL, DIAGONAL_SECUNDARIA
 */
typedef struct {
    int linha;
    int coluna;
    int tamanho;
    int orientacao;
} Navio;

/**
 * Estrutura que representa uma habilidade especial
 * @param tipo: CONE (0), CRUZ (1), OCTAEDRO (2)
 * @param origemLinha: linha do ponto de origem no tabuleiro principal
 * @param origemColuna: coluna do ponto de origem no tabuleiro principal
 * @param tamanhoMatriz: tamanho da matriz de habilidade (7x7)
 * @param matriz: matriz 7x7 com valores 0 (não afetado) e 1 (afetado)
 */
typedef struct {
    int tipo;
    int origemLinha;
    int origemColuna;
    int tamanhoMatriz;
    int matriz[TAMANHO_MATRIZ_HAB][TAMANHO_MATRIZ_HAB];
} Habilidade;

/* =====================================================================
 * FUNÇÕES - INICIALIZAÇÃO
 * ===================================================================== */

/**
 * Inicializa o tabuleiro preenchendo todas as posições com AGUA (0)
 * 
 * @param tabuleiro: array bidimensional 10x10
 * @return: void
 */
void inicializarTabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    int i, j;
    
    for (i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro[i][j] = AGUA;
        }
    }
}

/**
 * Inicializa uma matriz de habilidade com zeros (nenhuma área afetada)
 * 
 * @param matriz: matriz 7x7 a inicializar
 * @param tamanho: tamanho da matriz
 * @return: void
 */
void inicializarMatrizHabilidade(int matriz[TAMANHO_MATRIZ_HAB][TAMANHO_MATRIZ_HAB], 
                                  int tamanho) {
    int i, j;
    
    for (i = 0; i < tamanho; i++) {
        for (j = 0; j < tamanho; j++) {
            matriz[i][j] = 0;
        }
    }
}

/* =====================================================================
 * FUNÇÕES - VALIDAÇÃO
 * ===================================================================== */

/**
 * Valida se um navio pode ser posicionado no tabuleiro
 * (Mesmo código do nível anterior)
 * 
 * @param tabuleiro: array bidimensional 10x10
 * @param navio: estrutura com dados do navio a validar
 * @return: 1 se válido, 0 se inválido
 */
int validarPosicaoNavio(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
                        Navio navio) {
    int i;
    
    if (navio.linha < 0 || navio.linha >= TAMANHO_TABULEIRO) {
        printf("Erro: Navio fora dos limites de linha\n");
        return 0;
    }
    
    if (navio.coluna < 0 || navio.coluna >= TAMANHO_TABULEIRO) {
        printf("Erro: Navio fora dos limites de coluna\n");
        return 0;
    }
    
    if (navio.orientacao == HORIZONTAL) {
        if (navio.coluna + navio.tamanho > TAMANHO_TABULEIRO) {
            printf("Erro: Navio horizontal ultrapassa limite do tabuleiro\n");
            return 0;
        }
        
        for (i = 0; i < navio.tamanho; i++) {
            if (tabuleiro[navio.linha][navio.coluna + i] != AGUA) {
                printf("Erro: Navio horizontal se sobrepõe\n");
                return 0;
            }
        }
    } 
    else if (navio.orientacao == VERTICAL) {
        if (navio.linha + navio.tamanho > TAMANHO_TABULEIRO) {
            printf("Erro: Navio vertical ultrapassa limite do tabuleiro\n");
            return 0;
        }
        
        for (i = 0; i < navio.tamanho; i++) {
            if (tabuleiro[navio.linha + i][navio.coluna] != AGUA) {
                printf("Erro: Navio vertical se sobrepõe\n");
                return 0;
            }
        }
    }
    else if (navio.orientacao == DIAGONAL_PRINCIPAL) {
        if (navio.linha + navio.tamanho > TAMANHO_TABULEIRO) {
            printf("Erro: Diagonal principal ultrapassa limite\n");
            return 0;
        }
        if (navio.coluna + navio.tamanho > TAMANHO_TABULEIRO) {
            printf("Erro: Diagonal principal ultrapassa limite\n");
            return 0;
        }
        
        for (i = 0; i < navio.tamanho; i++) {
            if (tabuleiro[navio.linha + i][navio.coluna + i] != AGUA) {
                printf("Erro: Diagonal principal se sobrepõe\n");
                return 0;
            }
        }
    }
    else if (navio.orientacao == DIAGONAL_SECUNDARIA) {
        if (navio.linha + navio.tamanho > TAMANHO_TABULEIRO) {
            printf("Erro: Diagonal secundária ultrapassa limite\n");
            return 0;
        }
        if (navio.coluna - navio.tamanho + 1 < 0) {
            printf("Erro: Diagonal secundária ultrapassa limite\n");
            return 0;
        }
        
        for (i = 0; i < navio.tamanho; i++) {
            if (tabuleiro[navio.linha + i][navio.coluna - i] != AGUA) {
                printf("Erro: Diagonal secundária se sobrepõe\n");
                return 0;
            }
        }
    }
    else {
        printf("Erro: Orientação inválida\n");
        return 0;
    }
    
    return 1;
}

/* =====================================================================
 * FUNÇÕES - POSICIONAMENTO DE NAVIOS
 * ===================================================================== */

/**
 * Posiciona um navio no tabuleiro
 * (Mesmo código do nível anterior)
 * 
 * @param tabuleiro: array bidimensional 10x10
 * @param navio: estrutura com dados do navio a posicionar
 * @return: void
 */
void posicionarNavio(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
                     Navio navio) {
    int i;
    
    if (navio.orientacao == HORIZONTAL) {
        for (i = 0; i < navio.tamanho; i++) {
            tabuleiro[navio.linha][navio.coluna + i] = NAVIO;
        }
    } 
    else if (navio.orientacao == VERTICAL) {
        for (i = 0; i < navio.tamanho; i++) {
            tabuleiro[navio.linha + i][navio.coluna] = NAVIO;
        }
    }
    else if (navio.orientacao == DIAGONAL_PRINCIPAL) {
        for (i = 0; i < navio.tamanho; i++) {
            tabuleiro[navio.linha + i][navio.coluna + i] = NAVIO;
        }
    }
    else if (navio.orientacao == DIAGONAL_SECUNDARIA) {
        for (i = 0; i < navio.tamanho; i++) {
            tabuleiro[navio.linha + i][navio.coluna - i] = NAVIO;
        }
    }
}

/* =====================================================================
 * FUNÇÕES - CRIAÇÃO DINÂMICA DE MATRIZES DE HABILIDADE
 * ===================================================================== */

/**
 * Cria dinamicamente a matriz de habilidade CONE
 * 
 * Formato: Triângulo apontando para baixo com origem no topo
 * Usa condicionais dentro de loops aninhados (obrigatório por spec)
 * 
 * Fórmula matemática:
 *   - centerCol = tamanho / 2 (coluna central)
 *   - Uma célula em (i, j) é afetada se: |j - centerCol| <= i
 * 
 * @param matriz: matriz 7x7 a preencher
 * @param tamanho: tamanho da matriz (7)
 * @return: void
 */
void criarMatrizCone(int matriz[TAMANHO_MATRIZ_HAB][TAMANHO_MATRIZ_HAB], int tamanho) {
    int i, j;
    int centerCol = tamanho / 2;  /* Centro em 3 para matriz 7x7 */
    int maxRows = (tamanho / 2) + 1;  /* Limita altura do cone */
    
    printf("  ▶ Construindo matriz CONE dinamicamente:\n");
    printf("    - Centro da coluna: %d\n", centerCol);
    printf("    - Altura máxima: %d linhas\n", maxRows);
    printf("    - Usando conditionals em loops aninhados\n");
    
    /* Loop externo: itera linhas */
    for (i = 0; i < tamanho; i++) {
        /* Loop interno: itera colunas */
        for (j = 0; j < tamanho; j++) {
            /* Calcula distância horizontal do centro */
            int distancia = (j > centerCol) ? (j - centerCol) : (centerCol - j);
            
            /* CONDITIONAL: Cone expande conforme linha aumenta */
            /* Se distância <= linha E linha < altura máxima, então afetado */
            if (i < maxRows && distancia <= i) {
                matriz[i][j] = 1;  /* Afetado */
            } else {
                matriz[i][j] = 0;  /* Não afetado */
            }
        }
    }
    
    printf("    ✓ Matriz CONE criada com sucesso!\n\n");
}

/**
 * Cria dinamicamente a matriz de habilidade CRUZ
 * 
 * Formato: Cruz (+) com origem no centro
 * Usa condicionais dentro de loops aninhados (obrigatório por spec)
 * 
 * Fórmula matemática:
 *   - centerRow = tamanho / 2
 *   - centerCol = tamanho / 2
 *   - Uma célula em (i, j) é afetada se: i == centerRow OU j == centerCol
 * 
 * @param matriz: matriz 7x7 a preencher
 * @param tamanho: tamanho da matriz (7)
 * @return: void
 */
void criarMatrizCruz(int matriz[TAMANHO_MATRIZ_HAB][TAMANHO_MATRIZ_HAB], int tamanho) {
    int i, j;
    int centerRow = tamanho / 2;  /* Centro em 3 para matriz 7x7 */
    int centerCol = tamanho / 2;  /* Centro em 3 para matriz 7x7 */
    
    printf("  ▶ Construindo matriz CRUZ dinamicamente:\n");
    printf("    - Centro (linha, coluna): (%d, %d)\n", centerRow, centerCol);
    printf("    - Formando padrão + (4 direções cardinais)\n");
    printf("    - Usando conditionals em loops aninhados\n");
    
    /* Loop externo: itera linhas */
    for (i = 0; i < tamanho; i++) {
        /* Loop interno: itera colunas */
        for (j = 0; j < tamanho; j++) {
            /* CONDITIONAL: Afeta linha central OU coluna central */
            if (i == centerRow || j == centerCol) {
                matriz[i][j] = 1;  /* Afetado */
            } else {
                matriz[i][j] = 0;  /* Não afetado */
            }
        }
    }
    
    printf("    ✓ Matriz CRUZ criada com sucesso!\n\n");
}

/**
 * Cria dinamicamente a matriz de habilidade OCTAEDRO
 * 
 * Formato: Losango/Diamante (vista frontal de octaedro)
 * Usa condicionais dentro de loops aninhados (obrigatório por spec)
 * 
 * Fórmula matemática (Distância Manhattan):
 *   - centerRow = tamanho / 2
 *   - centerCol = tamanho / 2
 *   - radius = tamanho / 2
 *   - Uma célula em (i, j) é afetada se:
 *     |i - centerRow| + |j - centerCol| <= radius
 * 
 * @param matriz: matriz 7x7 a preencher
 * @param tamanho: tamanho da matriz (7)
 * @return: void
 */
void criarMatrizOctaedro(int matriz[TAMANHO_MATRIZ_HAB][TAMANHO_MATRIZ_HAB], int tamanho) {
    int i, j;
    int centerRow = tamanho / 2;  /* Centro em 3 para matriz 7x7 */
    int centerCol = tamanho / 2;  /* Centro em 3 para matriz 7x7 */
    int radius = tamanho / 2;      /* Raio = 3 para matriz 7x7 */
    
    printf("  ▶ Construindo matriz OCTAEDRO dinamicamente:\n");
    printf("    - Centro (linha, coluna): (%d, %d)\n", centerRow, centerCol);
    printf("    - Raio de efeito: %d\n", radius);
    printf("    - Usando Distância Manhattan e conditionals\n");
    printf("    - Fórmula: |i-centerRow| + |j-centerCol| <= radius\n");
    
    /* Loop externo: itera linhas */
    for (i = 0; i < tamanho; i++) {
        /* Loop interno: itera colunas */
        for (j = 0; j < tamanho; j++) {
            /* Calcula distâncias do centro (pode ficar negativa) */
            int rowDist = (i > centerRow) ? (i - centerRow) : (centerRow - i);
            int colDist = (j > centerCol) ? (j - centerCol) : (centerCol - j);
            int manhattanDist = rowDist + colDist;
            
            /* CONDITIONAL: Usa distância Manhattan */
            /* Se distância total <= raio, ponto está no diamante */
            if (manhattanDist <= radius) {
                matriz[i][j] = 1;  /* Afetado */
            } else {
                matriz[i][j] = 0;  /* Não afetado */
            }
        }
    }
    
    printf("    ✓ Matriz OCTAEDRO criada com sucesso!\n\n");
}

/* =====================================================================
 * FUNÇÕES - APLICAÇÃO DE HABILIDADES NO TABULEIRO
 * ===================================================================== */

/**
 * Limpa todas as áreas de habilidade do tabuleiro
 * Substitui HABILIDADE (5) por AGUA (0)
 * 
 * @param tabuleiro: array bidimensional 10x10
 * @return: void
 */
void limparHabilidadesDoTabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    int i, j;
    
    for (i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (j = 0; j < TAMANHO_TABULEIRO; j++) {
            if (tabuleiro[i][j] == HABILIDADE) {
                tabuleiro[i][j] = AGUA;
            }
        }
    }
}

/**
 * Aplica a matriz de habilidade ao tabuleiro principal
 * Sobrepõe a matriz de habilidade centrada no ponto de origem
 * Com validação de limites para evitar índices inválidos
 * 
 * @param tabuleiro: array bidimensional 10x10
 * @param habilidade: estrutura com dados da habilidade
 * @return: void
 */
void aplicarHabilidadeNoTabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
                                   Habilidade habilidade) {
    int i, j;
    int offsetLinha, offsetColuna;
    int boardRow, boardCol;
    
    printf("  ▶ Sobrepondo matriz de habilidade ao tabuleiro:\n");
    printf("    - Origem: [%d][%d]\n", habilidade.origemLinha, habilidade.origemColuna);
    printf("    - Tamanho da matriz: %dx%d\n", habilidade.tamanhoMatriz, habilidade.tamanhoMatriz);
    
    /* Calcula offset para centralizar a matriz no ponto de origem */
    offsetLinha = habilidade.origemLinha - (habilidade.tamanhoMatriz / 2);
    offsetColuna = habilidade.origemColuna - (habilidade.tamanhoMatriz / 2);
    
    printf("    - Offset calculado: [%d][%d]\n", offsetLinha, offsetColuna);
    printf("    - Aplicando validação de limites (0-9 em ambas dimensões)\n");
    
    int contadorAplicado = 0;
    
    /* Loop externo: itera linhas da matriz de habilidade */
    for (i = 0; i < habilidade.tamanhoMatriz; i++) {
        /* Loop interno: itera colunas da matriz de habilidade */
        for (j = 0; j < habilidade.tamanhoMatriz; j++) {
            /* Transforma coordenadas da matriz para o tabuleiro */
            boardRow = offsetLinha + i;
            boardCol = offsetColuna + j;
            
            /* CONDITIONAL: Validação de limites (obrigatória por spec) */
            /* Verifica se posição está dentro do tabuleiro 10x10 */
            if (boardRow >= 0 && boardRow < TAMANHO_TABULEIRO &&
                boardCol >= 0 && boardCol < TAMANHO_TABULEIRO) {
                
                /* Se célula na matriz de habilidade é 1 (afetada) */
                if (habilidade.matriz[i][j] == 1) {
                    /* Preserva navios: só marca como habilidade se for água */
                    if (tabuleiro[boardRow][boardCol] != NAVIO) {
                        tabuleiro[boardRow][boardCol] = HABILIDADE;
                        contadorAplicado++;
                    }
                }
            }
            /* Se fora de limites, silenciosamente ignora (spec: validação simplificada) */
        }
    }
    
    printf("    - Posições marcadas com habilidade: %d\n", contadorAplicado);
    printf("    ✓ Habilidade aplicada com sucesso!\n\n");
}

/* =====================================================================
 * FUNÇÕES - EXIBIÇÃO
 * ===================================================================== */

/**
 * Exibe uma matriz de habilidade (para depuração/visualização)
 * 
 * @param matriz: matriz 7x7 da habilidade
 * @param tamanho: tamanho da matriz
 * @param nome: nome da habilidade (para cabeçalho)
 * @return: void
 */
void exibirMatrizHabilidade(int matriz[TAMANHO_MATRIZ_HAB][TAMANHO_MATRIZ_HAB], 
                             int tamanho, const char* nome) {
    int i, j;
    
    printf("Matriz de Habilidade: %s (%dx%d)\n", nome, tamanho, tamanho);
    printf("┌");
    for (j = 0; j < tamanho; j++) {
        printf("───");
    }
    printf("┐\n");
    
    for (i = 0; i < tamanho; i++) {
        printf("│");
        for (j = 0; j < tamanho; j++) {
            if (matriz[i][j] == 0) {
                printf(" . ");
            } else {
                printf(" X ");
            }
        }
        printf("│\n");
    }
    
    printf("└");
    for (j = 0; j < tamanho; j++) {
        printf("───");
    }
    printf("┘\n\n");
}

/**
 * Exibe o tabuleiro no console de forma formatada
 * Mostra navios, água e áreas afetadas por habilidades
 * 
 * @param tabuleiro: array bidimensional 10x10
 * @param nomeHabilidade: nome da habilidade que está sendo exibida (opcional)
 * @return: void
 */
void exibirTabuleiroComHabilidade(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO],
                                   const char* nomeHabilidade) {
    int i, j;
    
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════════════════════\n");
    printf("                      BATALHA NAVAL - NÍVEL MESTRE\n");
    printf("                    Habilidade: %s\n", nomeHabilidade);
    printf("═══════════════════════════════════════════════════════════════════════════════\n\n");
    
    /* Cabeçalho com índices de coluna */
    printf("     ");
    for (j = 0; j < TAMANHO_TABULEIRO; j++) {
        printf(" %d ", j);
    }
    printf("\n");
    
    /* Linha separadora */
    printf("   ┌");
    for (j = 0; j < TAMANHO_TABULEIRO; j++) {
        printf("───");
    }
    printf("┐\n");
    
    /* Exibe cada linha */
    for (i = 0; i < TAMANHO_TABULEIRO; i++) {
        printf(" %d │", i);
        
        for (j = 0; j < TAMANHO_TABULEIRO; j++) {
            if (tabuleiro[i][j] == AGUA) {
                printf(" . ");
            } 
            else if (tabuleiro[i][j] == NAVIO) {
                printf(" N ");
            }
            else if (tabuleiro[i][j] == HABILIDADE) {
                printf(" X ");
            }
        }
        printf("│\n");
    }
    
    /* Linha separadora inferior */
    printf("   └");
    for (j = 0; j < TAMANHO_TABULEIRO; j++) {
        printf("───");
    }
    printf("┘\n\n");
    
    /* Legenda */
    printf("Legenda:\n");
    printf("  . = Água (0)\n");
    printf("  N = Navio (3)\n");
    printf("  X = Área Afetada pela Habilidade (5)\n\n");
}

/**
 * Exibe informações sobre um navio (para depuração)
 * 
 * @param numero: número do navio (1-4)
 * @param navio: estrutura com dados do navio
 * @return: void
 */
void exibirInfoNavio(int numero, Navio navio) {
    const char* orientacoes[] = {"Horizontal", "Vertical", "Diagonal Principal", "Diagonal Secundária"};
    
    printf("Navio %d (%s):\n", numero, orientacoes[navio.orientacao]);
    printf("  Coordenadas iniciais: Linha %d, Coluna %d\n", navio.linha, navio.coluna);
    printf("  Tamanho: %d posições\n", navio.tamanho);
    
    if (navio.orientacao == HORIZONTAL) {
        printf("  Posições: [%d][%d] até [%d][%d]\n", 
               navio.linha, navio.coluna, 
               navio.linha, navio.coluna + navio.tamanho - 1);
    }
    else if (navio.orientacao == VERTICAL) {
        printf("  Posições: [%d][%d] até [%d][%d]\n", 
               navio.linha, navio.coluna, 
               navio.linha + navio.tamanho - 1, navio.coluna);
    }
    else if (navio.orientacao == DIAGONAL_PRINCIPAL) {
        printf("  Posições: [%d][%d] até [%d][%d] (↘)\n", 
               navio.linha, navio.coluna, 
               navio.linha + navio.tamanho - 1, navio.coluna + navio.tamanho - 1);
    }
    else if (navio.orientacao == DIAGONAL_SECUNDARIA) {
        printf("  Posições: [%d][%d] até [%d][%d] (↙)\n", 
               navio.linha, navio.coluna, 
               navio.linha + navio.tamanho - 1, navio.coluna - navio.tamanho + 1);
    }
    printf("\n");
}

/* =====================================================================
 * FUNÇÃO PRINCIPAL
 * ===================================================================== */

int main() {
    /* Declaração do tabuleiro */
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];
    int tabuleiroCopia[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];
    
    /* Declaração dos navios */
    Navio navio1, navio2, navio3, navio4;
    
    /* Declaração das habilidades */
    Habilidade cone, cruz, octaedro;
    
    printf("\n");
    printf("╔═══════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                  BEM-VINDO AO JOGO DE BATALHA NAVAL                          ║\n");
    printf("║                            NÍVEL MESTRE                                      ║\n");
    printf("║                                                                               ║\n");
    printf("║  Objetivo: Implementar habilidades especiais com áreas de efeito             ║\n");
    printf("║  - 4 navios posicionados (2 H/V + 2 diagonais)                              ║\n");
    printf("║  - 3 habilidades: CONE, CRUZ, OCTAEDRO                                       ║\n");
    printf("║  - Matrizes construídas dinamicamente com loops aninhados                    ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════════════════╝\n");
    printf("\n");
    
    /* ==================== INICIALIZAÇÃO ==================== */
    printf("▶ Inicializando tabuleiro...\n");
    inicializarTabuleiro(tabuleiro);
    printf("✓ Tabuleiro inicializado com sucesso!\n\n");
    
    /* ==================== POSICIONAMENTO DE NAVIOS ==================== */
    printf("▶ Posicionando navios...\n\n");
    
    /* Navio 1 - Horizontal */
    printf("  ▶ Navio 1 (HORIZONTAL)...\n");
    navio1.linha = 2;
    navio1.coluna = 1;
    navio1.tamanho = TAMANHO_NAVIO;
    navio1.orientacao = HORIZONTAL;
    exibirInfoNavio(1, navio1);
    
    if (validarPosicaoNavio(tabuleiro, navio1)) {
        posicionarNavio(tabuleiro, navio1);
        printf("  ✓ Navio 1 posicionado com sucesso!\n\n");
    } else {
        printf("  ✗ Erro ao posicionar navio 1!\n");
        return 1;
    }
    
    /* Navio 2 - Vertical */
    printf("  ▶ Navio 2 (VERTICAL)...\n");
    navio2.linha = 5;
    navio2.coluna = 7;
    navio2.tamanho = TAMANHO_NAVIO;
    navio2.orientacao = VERTICAL;
    exibirInfoNavio(2, navio2);
    
    if (validarPosicaoNavio(tabuleiro, navio2)) {
        posicionarNavio(tabuleiro, navio2);
        printf("  ✓ Navio 2 posicionado com sucesso!\n\n");
    } else {
        printf("  ✗ Erro ao posicionar navio 2!\n");
        return 1;
    }
    
    /* Navio 3 - Diagonal Principal */
    printf("  ▶ Navio 3 (DIAGONAL PRINCIPAL ↘)...\n");
    navio3.linha = 0;
    navio3.coluna = 5;
    navio3.tamanho = TAMANHO_NAVIO;
    navio3.orientacao = DIAGONAL_PRINCIPAL;
    exibirInfoNavio(3, navio3);
    
    if (validarPosicaoNavio(tabuleiro, navio3)) {
        posicionarNavio(tabuleiro, navio3);
        printf("  ✓ Navio 3 posicionado com sucesso!\n\n");
    } else {
        printf("  ✗ Erro ao posicionar navio 3!\n");
        return 1;
    }
    
    /* Navio 4 - Diagonal Secundária */
    printf("  ▶ Navio 4 (DIAGONAL SECUNDÁRIA ↙)...\n");
    navio4.linha = 5;
    navio4.coluna = 4;
    navio4.tamanho = TAMANHO_NAVIO;
    navio4.orientacao = DIAGONAL_SECUNDARIA;
    exibirInfoNavio(4, navio4);
    
    if (validarPosicaoNavio(tabuleiro, navio4)) {
        posicionarNavio(tabuleiro, navio4);
        printf("  ✓ Navio 4 posicionado com sucesso!\n\n");
    } else {
        printf("  ✗ Erro ao posicionar navio 4!\n");
        return 1;
    }
    
    printf("═══════════════════════════════════════════════════════════════════════════════\n\n");
    
    /* ==================== CRIAÇÃO DE HABILIDADES ==================== */
    printf("▶ Criando matrizes de habilidades dinamicamente...\n\n");
    
    /* Habilidade 1: CONE */
    printf("1️⃣  HABILIDADE: CONE\n");
    printf("───────────────────────────────────────────────────────────────────────────────\n");
    cone.tipo = CONE;
    cone.origemLinha = 1;
    cone.origemColuna = 4;
    cone.tamanhoMatriz = TAMANHO_MATRIZ_HAB;
    inicializarMatrizHabilidade(cone.matriz, TAMANHO_MATRIZ_HAB);
    criarMatrizCone(cone.matriz, TAMANHO_MATRIZ_HAB);
    exibirMatrizHabilidade(cone.matriz, TAMANHO_MATRIZ_HAB, "CONE");
    
    /* Habilidade 2: CRUZ */
    printf("2️⃣  HABILIDADE: CRUZ\n");
    printf("───────────────────────────────────────────────────────────────────────────────\n");
    cruz.tipo = CRUZ;
    cruz.origemLinha = 4;
    cruz.origemColuna = 4;
    cruz.tamanhoMatriz = TAMANHO_MATRIZ_HAB;
    inicializarMatrizHabilidade(cruz.matriz, TAMANHO_MATRIZ_HAB);
    criarMatrizCruz(cruz.matriz, TAMANHO_MATRIZ_HAB);
    exibirMatrizHabilidade(cruz.matriz, TAMANHO_MATRIZ_HAB, "CRUZ");
    
    /* Habilidade 3: OCTAEDRO */
    printf("3️⃣  HABILIDADE: OCTAEDRO\n");
    printf("───────────────────────────────────────────────────────────────────────────────\n");
    octaedro.tipo = OCTAEDRO;
    octaedro.origemLinha = 4;
    octaedro.origemColuna = 4;
    octaedro.tamanhoMatriz = TAMANHO_MATRIZ_HAB;
    inicializarMatrizHabilidade(octaedro.matriz, TAMANHO_MATRIZ_HAB);
    criarMatrizOctaedro(octaedro.matriz, TAMANHO_MATRIZ_HAB);
    exibirMatrizHabilidade(octaedro.matriz, TAMANHO_MATRIZ_HAB, "OCTAEDRO");
    
    printf("═══════════════════════════════════════════════════════════════════════════════\n\n");
    
    /* ==================== EXIBIÇÃO COM HABILIDADE 1: CONE ==================== */
    printf("▶ Aplicando HABILIDADE 1: CONE ao tabuleiro...\n");
    printf("───────────────────────────────────────────────────────────────────────────────\n");
    
    /* Copia tabuleiro para não perder navios */
    memcpy(tabuleiroCopia, tabuleiro, sizeof(tabuleiro));
    aplicarHabilidadeNoTabuleiro(tabuleiroCopia, cone);
    exibirTabuleiroComHabilidade(tabuleiroCopia, "CONE (▽)");
    
    printf("Pressione ENTER para continuar...\n\n");
    getchar();
    
    /* ==================== EXIBIÇÃO COM HABILIDADE 2: CRUZ ==================== */
    printf("▶ Aplicando HABILIDADE 2: CRUZ ao tabuleiro...\n");
    printf("───────────────────────────────────────────────────────────────────────────────\n");
    
    /* Copia tabuleiro novamente */
    memcpy(tabuleiroCopia, tabuleiro, sizeof(tabuleiro));
    aplicarHabilidadeNoTabuleiro(tabuleiroCopia, cruz);
    exibirTabuleiroComHabilidade(tabuleiroCopia, "CRUZ (+)");
    
    printf("Pressione ENTER para continuar...\n\n");
    getchar();
    
    /* ==================== EXIBIÇÃO COM HABILIDADE 3: OCTAEDRO ==================== */
    printf("▶ Aplicando HABILIDADE 3: OCTAEDRO ao tabuleiro...\n");
    printf("───────────────────────────────────────────────────────────────────────────────\n");
    
    /* Copia tabuleiro novamente */
    memcpy(tabuleiroCopia, tabuleiro, sizeof(tabuleiro));
    aplicarHabilidadeNoTabuleiro(tabuleiroCopia, octaedro);
    exibirTabuleiroComHabilidade(tabuleiroCopia, "OCTAEDRO (◊)");
    
    /* ==================== RESUMO FINAL ==================== */
    printf("═══════════════════════════════════════════════════════════════════════════════\n");
    printf("RESUMO DA IMPLEMENTAÇÃO NÍVEL MESTRE:\n");
    printf("───────────────────────────────────────────────────────────────────────────────\n");
    printf("✓ Navios posicionados: 4 (2 H/V + 2 diagonais)\n");
    printf("✓ Matrizes de habilidade: 3 (Cone, Cruz, Octaedro)\n");
    printf("✓ Construção dinâmica: Loops aninhados + condicionais\n");
    printf("✓ Tamanho das matrizes: 7×7\n");
    printf("✓ Overlay com validação de limites: Implementado\n");
    printf("✓ Visualização: Tabuleiro 10×10 com formatação\n");
    printf("───────────────────────────────────────────────────────────────────────────────\n");
    printf("Conceitos demonstrados:\n");
    printf("  • Arrays multidimensionais e matrizes\n");
    printf("  • Loops aninhados com condicionais\n");
    printf("  • Transformação de coordenadas\n");
    printf("  • Geometria 2D (triangular, ortogonal, Manhattan)\n");
    printf("  • Validação de limites\n");
    printf("  • Estruturas de dados e typedef\n");
    printf("═══════════════════════════════════════════════════════════════════════════════\n\n");
    
    printf("✓ Programa finalizado com sucesso!\n\n");
    
    return 0;
}

/* =====================================================================
 * FIM DO PROGRAMA
 * ===================================================================== */
