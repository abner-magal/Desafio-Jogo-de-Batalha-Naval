/*
 * =====================================================================
 * BATALHA NAVAL - NÍVEL NOVATO
 * =====================================================================
 * 
 * Objetivo: Criar um jogo de Batalha Naval básico com posicionamento
 *           de navios em um tabuleiro 10x10.
 * 
 * Autor: Desafio Jogo de Batalha Naval
 * Data: Novembro 2025
 * 
 * =====================================================================
 */

#include <stdio.h>
#include <string.h>

/* =====================================================================
 * CONSTANTES E DEFINIÇÕES
 * ===================================================================== */

#define TAMANHO_TABULEIRO 10      /* Tamanho do tabuleiro (10x10) */
#define TAMANHO_NAVIO 3           /* Cada navio ocupa 3 posições */
#define AGUA 0                    /* Representação de água no tabuleiro */
#define NAVIO 3                   /* Representação de navio no tabuleiro */

/* Orientações dos navios */
#define HORIZONTAL 0
#define VERTICAL 1

/* =====================================================================
 * ESTRUTURAS DE DADOS
 * ===================================================================== */

/**
 * Estrutura que representa um navio
 * @param linha: posição inicial em linhas (0-9)
 * @param coluna: posição inicial em colunas (0-9)
 * @param tamanho: número de posições que o navio ocupa
 * @param orientacao: HORIZONTAL (0) ou VERTICAL (1)
 */
typedef struct {
    int linha;
    int coluna;
    int tamanho;
    int orientacao;
} Navio;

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
    
    /* Loop externo para cada linha */
    for (i = 0; i < TAMANHO_TABULEIRO; i++) {
        /* Loop interno para cada coluna */
        for (j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro[i][j] = AGUA;  /* Preenche com 0 (água) */
        }
    }
}

/* =====================================================================
 * FUNÇÕES - VALIDAÇÃO
 * ===================================================================== */

/**
 * Valida se um navio pode ser posicionado no tabuleiro
 * Verifica:
 *   - Se está completamente dentro dos limites (0-9)
 *   - Se não há sobreposição com navios já posicionados
 * 
 * @param tabuleiro: array bidimensional 10x10
 * @param navio: estrutura com dados do navio a validar
 * @return: 1 se válido, 0 se inválido
 */
int validarPosicaoNavio(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
                        Navio navio) {
    int i;
    
    /* Validação de limites do tabuleiro */
    if (navio.linha < 0 || navio.linha >= TAMANHO_TABULEIRO) {
        printf("Erro: Navio fora dos limites de linha\n");
        return 0;
    }
    
    if (navio.coluna < 0 || navio.coluna >= TAMANHO_TABULEIRO) {
        printf("Erro: Navio fora dos limites de coluna\n");
        return 0;
    }
    
    /* Validação de limites específica para cada orientação */
    if (navio.orientacao == HORIZONTAL) {
        /* Para navio horizontal, verifica se cabe nas colunas */
        if (navio.coluna + navio.tamanho > TAMANHO_TABULEIRO) {
            printf("Erro: Navio horizontal ultrapassa limite do tabuleiro\n");
            return 0;
        }
        
        /* Verifica sobreposição em posição horizontal */
        for (i = 0; i < navio.tamanho; i++) {
            if (tabuleiro[navio.linha][navio.coluna + i] != AGUA) {
                printf("Erro: Navio horizontal se sobrepõe com navio existente\n");
                return 0;
            }
        }
    } 
    else if (navio.orientacao == VERTICAL) {
        /* Para navio vertical, verifica se cabe nas linhas */
        if (navio.linha + navio.tamanho > TAMANHO_TABULEIRO) {
            printf("Erro: Navio vertical ultrapassa limite do tabuleiro\n");
            return 0;
        }
        
        /* Verifica sobreposição em posição vertical */
        for (i = 0; i < navio.tamanho; i++) {
            if (tabuleiro[navio.linha + i][navio.coluna] != AGUA) {
                printf("Erro: Navio vertical se sobrepõe com navio existente\n");
                return 0;
            }
        }
    } 
    else {
        printf("Erro: Orientação inválida\n");
        return 0;
    }
    
    return 1;  /* Navio é válido */
}

/* =====================================================================
 * FUNÇÕES - POSICIONAMENTO DE NAVIOS
 * ===================================================================== */

/**
 * Posiciona um navio no tabuleiro
 * Marca todas as posições ocupadas pelo navio com NAVIO (3)
 * 
 * @param tabuleiro: array bidimensional 10x10
 * @param navio: estrutura com dados do navio a posicionar
 * @return: void (assume que o navio já foi validado)
 */
void posicionarNavio(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
                     Navio navio) {
    int i;
    
    if (navio.orientacao == HORIZONTAL) {
        /* Preenche as posições horizontais com NAVIO (3) */
        for (i = 0; i < navio.tamanho; i++) {
            tabuleiro[navio.linha][navio.coluna + i] = NAVIO;
        }
    } 
    else if (navio.orientacao == VERTICAL) {
        /* Preenche as posições verticais com NAVIO (3) */
        for (i = 0; i < navio.tamanho; i++) {
            tabuleiro[navio.linha + i][navio.coluna] = NAVIO;
        }
    }
}

/* =====================================================================
 * FUNÇÕES - EXIBIÇÃO
 * ===================================================================== */

/**
 * Exibe o tabuleiro no console de forma formatada
 * Mostra:
 *   - Cabeçalho com índices de coluna (0-9)
 *   - Cada linha com seu índice (0-9)
 *   - Espaços entre elementos para melhor visualização
 *   - Legenda: 0 = água (.), 3 = navio (N)
 * 
 * @param tabuleiro: array bidimensional 10x10
 * @return: void
 */
void exibirTabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    int i, j;
    
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════════════════════\n");
    printf("                        BATALHA NAVAL - NÍVEL NOVATO\n");
    printf("                             Tabuleiro 10x10\n");
    printf("═══════════════════════════════════════════════════════════════════════════════\n\n");
    
    /* Exibe o cabeçalho com os índices das colunas */
    printf("     ");  /* Espaço para a coluna de índices de linhas */
    for (j = 0; j < TAMANHO_TABULEIRO; j++) {
        printf(" %d ", j);
    }
    printf("\n");
    
    /* Linha separadora após cabeçalho */
    printf("   ┌");
    for (j = 0; j < TAMANHO_TABULEIRO; j++) {
        printf("───");
    }
    printf("┐\n");
    
    /* Loop para exibir cada linha do tabuleiro */
    for (i = 0; i < TAMANHO_TABULEIRO; i++) {
        printf(" %d │", i);  /* Índice da linha */
        
        /* Loop para exibir cada coluna */
        for (j = 0; j < TAMANHO_TABULEIRO; j++) {
            if (tabuleiro[i][j] == AGUA) {
                printf(" . ");  /* Ponto representa água */
            } 
            else if (tabuleiro[i][j] == NAVIO) {
                printf(" N ");  /* N representa navio */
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
    printf("  N = Navio (3)\n\n");
}

/* =====================================================================
 * FUNÇÃO PRINCIPAL
 * ===================================================================== */

int main() {
    /* Declaração do tabuleiro (array bidimensional 10x10) */
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];
    
    /* Declaração dos dois navios */
    Navio navio1, navio2;
    
    printf("\n");
    printf("╔═══════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                  BEM-VINDO AO JOGO DE BATALHA NAVAL                          ║\n");
    printf("║                            NÍVEL NOVATO                                      ║\n");
    printf("║                                                                               ║\n");
    printf("║  Objetivo: Posicionar 2 navios em um tabuleiro 10x10                         ║\n");
    printf("║  - 1 navio horizontal (3 posições)                                           ║\n");
    printf("║  - 1 navio vertical (3 posições)                                            ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════════════════╝\n");
    printf("\n");
    
    /* ==================== INICIALIZAÇÃO ==================== */
    printf("▶ Inicializando o tabuleiro...\n");
    inicializarTabuleiro(tabuleiro);
    printf("✓ Tabuleiro inicializado com sucesso!\n\n");
    
    /* ==================== NAVIO 1 - HORIZONTAL ==================== */
    printf("▶ Posicionando navio 1 (HORIZONTAL)...\n");
    
    /* Define características do primeiro navio */
    navio1.linha = 2;           /* Linha 2 */
    navio1.coluna = 1;          /* Começando na coluna 1 */
    navio1.tamanho = TAMANHO_NAVIO;  /* Tamanho: 3 posições */
    navio1.orientacao = HORIZONTAL;   /* Orientação: horizontal */
    
    printf("  Coordenadas: Linha %d, Coluna %d\n", navio1.linha, navio1.coluna);
    printf("  Orientação: Horizontal\n");
    printf("  Tamanho: %d posições\n", navio1.tamanho);
    
    /* Valida e posiciona o navio */
    if (validarPosicaoNavio(tabuleiro, navio1)) {
        posicionarNavio(tabuleiro, navio1);
        printf("✓ Navio 1 posicionado com sucesso!\n\n");
    } else {
        printf("✗ Erro ao posicionar navio 1!\n");
        printf("✗ Encerrando programa...\n\n");
        return 1;
    }
    
    /* ==================== NAVIO 2 - VERTICAL ==================== */
    printf("▶ Posicionando navio 2 (VERTICAL)...\n");
    
    /* Define características do segundo navio */
    navio2.linha = 5;           /* Começando na linha 5 */
    navio2.coluna = 7;          /* Coluna 7 */
    navio2.tamanho = TAMANHO_NAVIO;  /* Tamanho: 3 posições */
    navio2.orientacao = VERTICAL;     /* Orientação: vertical */
    
    printf("  Coordenadas: Linha %d, Coluna %d\n", navio2.linha, navio2.coluna);
    printf("  Orientação: Vertical\n");
    printf("  Tamanho: %d posições\n", navio2.tamanho);
    
    /* Valida e posiciona o navio */
    if (validarPosicaoNavio(tabuleiro, navio2)) {
        posicionarNavio(tabuleiro, navio2);
        printf("✓ Navio 2 posicionado com sucesso!\n\n");
    } else {
        printf("✗ Erro ao posicionar navio 2!\n");
        printf("✗ Encerrando programa...\n\n");
        return 1;
    }
    
    /* ==================== EXIBIÇÃO DO RESULTADO ==================== */
    exibirTabuleiro(tabuleiro);
    
    /* ==================== INFORMAÇÕES FINAIS ==================== */
    printf("═══════════════════════════════════════════════════════════════════════════════\n");
    printf("RESUMO DO POSICIONAMENTO:\n");
    printf("───────────────────────────────────────────────────────────────────────────────\n");
    printf("Navio 1 (Horizontal): Linha %d, Colunas %d-%d\n", 
           navio1.linha, navio1.coluna, navio1.coluna + navio1.tamanho - 1);
    printf("Navio 2 (Vertical):   Coluna %d, Linhas %d-%d\n", 
           navio2.coluna, navio2.linha, navio2.linha + navio2.tamanho - 1);
    printf("───────────────────────────────────────────────────────────────────────────────\n");
    printf("Total de posições ocupadas: %d\n", navio1.tamanho + navio2.tamanho);
    printf("Total de posições no tabuleiro: %d\n", TAMANHO_TABULEIRO * TAMANHO_TABULEIRO);
    printf("═══════════════════════════════════════════════════════════════════════════════\n\n");
    
    printf("✓ Programa finalizado com sucesso!\n\n");
    
    return 0;
}

/* =====================================================================
 * FIM DO PROGRAMA
 * ===================================================================== */
