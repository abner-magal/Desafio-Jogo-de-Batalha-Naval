/*
 * =====================================================================
 * BATALHA NAVAL - NÍVEL AVENTUREIRO
 * =====================================================================
 * 
 * Objetivo: Aprimorar o jogo de Batalha Naval adicionando suporte para
 *           navios posicionados na diagonal. Total de 4 navios:
 *           2 navios horizontais/verticais + 2 navios diagonais.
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
#define HORIZONTAL 0              /* Orientação: horizontal (→) */
#define VERTICAL 1                /* Orientação: vertical (↓) */
#define DIAGONAL_PRINCIPAL 2      /* Orientação: diagonal principal (↘) */
#define DIAGONAL_SECUNDARIA 3     /* Orientação: diagonal secundária (↙) */

/* =====================================================================
 * ESTRUTURAS DE DADOS
 * ===================================================================== */

/**
 * Estrutura que representa um navio
 * @param linha: posição inicial em linhas (0-9)
 * @param coluna: posição inicial em colunas (0-9)
 * @param tamanho: número de posições que o navio ocupa
 * @param orientacao: HORIZONTAL (0), VERTICAL (1), DIAGONAL_PRINCIPAL (2), 
 *                    ou DIAGONAL_SECUNDARIA (3)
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
 *   - Suporta 4 orientações: horizontal, vertical e diagonais
 * 
 * @param tabuleiro: array bidimensional 10x10
 * @param navio: estrutura com dados do navio a validar
 * @return: 1 se válido, 0 se inválido
 */
int validarPosicaoNavio(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
                        Navio navio) {
    int i;
    
    /* Validação de limites iniciais do tabuleiro */
    if (navio.linha < 0 || navio.linha >= TAMANHO_TABULEIRO) {
        printf("Erro: Navio fora dos limites de linha\n");
        return 0;
    }
    
    if (navio.coluna < 0 || navio.coluna >= TAMANHO_TABULEIRO) {
        printf("Erro: Navio fora dos limites de coluna\n");
        return 0;
    }
    
    /* ==================== VALIDAÇÃO POR ORIENTAÇÃO ==================== */
    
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
    else if (navio.orientacao == DIAGONAL_PRINCIPAL) {
        /* Para navio diagonal principal (↘): linha e coluna aumentam juntas */
        /* Validar limites: ambas linha e coluna devem caber */
        if (navio.linha + navio.tamanho > TAMANHO_TABULEIRO) {
            printf("Erro: Diagonal principal ultrapassa limite de linhas\n");
            return 0;
        }
        if (navio.coluna + navio.tamanho > TAMANHO_TABULEIRO) {
            printf("Erro: Diagonal principal ultrapassa limite de colunas\n");
            return 0;
        }
        
        /* Verifica sobreposição em posição diagonal principal */
        for (i = 0; i < navio.tamanho; i++) {
            if (tabuleiro[navio.linha + i][navio.coluna + i] != AGUA) {
                printf("Erro: Diagonal principal se sobrepõe em [%d][%d]\n", 
                       navio.linha + i, navio.coluna + i);
                return 0;
            }
        }
    }
    else if (navio.orientacao == DIAGONAL_SECUNDARIA) {
        /* Para navio diagonal secundária (↙): linha aumenta, coluna diminui */
        /* Validar limites: linha aumenta, coluna pode ficar negativa */
        if (navio.linha + navio.tamanho > TAMANHO_TABULEIRO) {
            printf("Erro: Diagonal secundária ultrapassa limite de linhas\n");
            return 0;
        }
        if (navio.coluna - navio.tamanho + 1 < 0) {
            printf("Erro: Diagonal secundária ultrapassa limite de colunas (negativo)\n");
            return 0;
        }
        
        /* Verifica sobreposição em posição diagonal secundária */
        for (i = 0; i < navio.tamanho; i++) {
            if (tabuleiro[navio.linha + i][navio.coluna - i] != AGUA) {
                printf("Erro: Diagonal secundária se sobrepõe em [%d][%d]\n", 
                       navio.linha + i, navio.coluna - i);
                return 0;
            }
        }
    }
    else {
        printf("Erro: Orientação inválida (%d)\n", navio.orientacao);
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
 * Suporta 4 orientações: horizontal, vertical e diagonais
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
    else if (navio.orientacao == DIAGONAL_PRINCIPAL) {
        /* Preenche as posições diagonais principais (↘) com NAVIO (3) */
        /* Linha e coluna aumentam simultaneamente */
        for (i = 0; i < navio.tamanho; i++) {
            tabuleiro[navio.linha + i][navio.coluna + i] = NAVIO;
        }
    }
    else if (navio.orientacao == DIAGONAL_SECUNDARIA) {
        /* Preenche as posições diagonais secundárias (↙) com NAVIO (3) */
        /* Linha aumenta, coluna diminui simultaneamente */
        for (i = 0; i < navio.tamanho; i++) {
            tabuleiro[navio.linha + i][navio.coluna - i] = NAVIO;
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
    printf("                      BATALHA NAVAL - NÍVEL AVENTUREIRO\n");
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
    
    /* Exibir posições específicas por orientação */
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
    /* Declaração do tabuleiro (array bidimensional 10x10) */
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];
    
    /* Declaração dos quatro navios */
    Navio navio1, navio2, navio3, navio4;
    
    printf("\n");
    printf("╔═══════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                  BEM-VINDO AO JOGO DE BATALHA NAVAL                          ║\n");
    printf("║                          NÍVEL AVENTUREIRO                                   ║\n");
    printf("║                                                                               ║\n");
    printf("║  Objetivo: Posicionar 4 navios em um tabuleiro 10x10                         ║\n");
    printf("║  - 2 navios horizontais/verticais (3 posições cada)                          ║\n");
    printf("║  - 2 navios diagonais (3 posições cada)                                     ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════════════════╝\n");
    printf("\n");
    
    /* ==================== INICIALIZAÇÃO ==================== */
    printf("▶ Inicializando o tabuleiro...\n");
    inicializarTabuleiro(tabuleiro);
    printf("✓ Tabuleiro inicializado com sucesso!\n\n");
    
    /* ==================== NAVIO 1 - HORIZONTAL ==================== */
    printf("▶ Posicionando navio 1 (HORIZONTAL)...\n");
    
    navio1.linha = 2;
    navio1.coluna = 1;
    navio1.tamanho = TAMANHO_NAVIO;
    navio1.orientacao = HORIZONTAL;
    
    exibirInfoNavio(1, navio1);
    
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
    
    navio2.linha = 5;
    navio2.coluna = 7;
    navio2.tamanho = TAMANHO_NAVIO;
    navio2.orientacao = VERTICAL;
    
    exibirInfoNavio(2, navio2);
    
    if (validarPosicaoNavio(tabuleiro, navio2)) {
        posicionarNavio(tabuleiro, navio2);
        printf("✓ Navio 2 posicionado com sucesso!\n\n");
    } else {
        printf("✗ Erro ao posicionar navio 2!\n");
        printf("✗ Encerrando programa...\n\n");
        return 1;
    }
    
    /* ==================== NAVIO 3 - DIAGONAL PRINCIPAL ==================== */
    printf("▶ Posicionando navio 3 (DIAGONAL PRINCIPAL ↘)...\n");
    
    navio3.linha = 0;
    navio3.coluna = 5;
    navio3.tamanho = TAMANHO_NAVIO;
    navio3.orientacao = DIAGONAL_PRINCIPAL;
    
    exibirInfoNavio(3, navio3);
    
    if (validarPosicaoNavio(tabuleiro, navio3)) {
        posicionarNavio(tabuleiro, navio3);
        printf("✓ Navio 3 posicionado com sucesso!\n\n");
    } else {
        printf("✗ Erro ao posicionar navio 3!\n");
        printf("✗ Encerrando programa...\n\n");
        return 1;
    }
    
    /* ==================== NAVIO 4 - DIAGONAL SECUNDÁRIA ==================== */
    printf("▶ Posicionando navio 4 (DIAGONAL SECUNDÁRIA ↙)...\n");
    
    navio4.linha = 5;
    navio4.coluna = 4;
    navio4.tamanho = TAMANHO_NAVIO;
    navio4.orientacao = DIAGONAL_SECUNDARIA;
    
    exibirInfoNavio(4, navio4);
    
    if (validarPosicaoNavio(tabuleiro, navio4)) {
        posicionarNavio(tabuleiro, navio4);
        printf("✓ Navio 4 posicionado com sucesso!\n\n");
    } else {
        printf("✗ Erro ao posicionar navio 4!\n");
        printf("✗ Encerrando programa...\n\n");
        return 1;
    }
    
    /* ==================== EXIBIÇÃO DO RESULTADO ==================== */
    exibirTabuleiro(tabuleiro);
    
    /* ==================== INFORMAÇÕES FINAIS ==================== */
    printf("═══════════════════════════════════════════════════════════════════════════════\n");
    printf("RESUMO DO POSICIONAMENTO:\n");
    printf("───────────────────────────────────────────────────────────────────────────────\n");
    printf("Navio 1 (Horizontal):         Linha %d, Colunas %d-%d\n", 
           navio1.linha, navio1.coluna, navio1.coluna + navio1.tamanho - 1);
    printf("Navio 2 (Vertical):           Coluna %d, Linhas %d-%d\n", 
           navio2.coluna, navio2.linha, navio2.linha + navio2.tamanho - 1);
    printf("Navio 3 (Diagonal Principal): Início [%d][%d], Fim [%d][%d]\n",
           navio3.linha, navio3.coluna,
           navio3.linha + navio3.tamanho - 1, navio3.coluna + navio3.tamanho - 1);
    printf("Navio 4 (Diagonal Secundária): Início [%d][%d], Fim [%d][%d]\n",
           navio4.linha, navio4.coluna,
           navio4.linha + navio4.tamanho - 1, navio4.coluna - navio4.tamanho + 1);
    printf("───────────────────────────────────────────────────────────────────────────────\n");
    printf("Total de navios posicionados: 4\n");
    printf("Total de posições ocupadas: %d\n", navio1.tamanho + navio2.tamanho + navio3.tamanho + navio4.tamanho);
    printf("Total de posições no tabuleiro: %d\n", TAMANHO_TABULEIRO * TAMANHO_TABULEIRO);
    printf("═══════════════════════════════════════════════════════════════════════════════\n\n");
    
    printf("✓ Programa finalizado com sucesso!\n\n");
    
    return 0;
}

/* =====================================================================
 * FIM DO PROGRAMA
 * ===================================================================== */
