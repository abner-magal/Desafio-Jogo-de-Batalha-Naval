# =====================================================================
# MAKEFILE - BATALHA NAVAL - NÍVEL AVENTUREIRO
# =====================================================================
# 
# Este Makefile automatiza a compilação, execução e limpeza do programa
# de Batalha Naval - Nível Aventureiro em linguagem C.
#
# Uso:
#   make           - Compila o programa
#   make run       - Compila e executa
#   make clean     - Remove arquivos compilados
#   make rebuild   - Limpa e recompila
#
# =====================================================================

# ==================== VARIÁVEIS DE COMPILAÇÃO ====================

# Compilador C a ser utilizado
CC = gcc

# Flags de compilação
# -Wall: exibe todos os warnings
# -Wextra: exibe warnings adicionais
# -std=c99: usa o padrão C99
# -pedantic: segue o padrão POSIX
CFLAGS = -Wall -Wextra -std=c99 -pedantic

# Nome do arquivo executável gerado
EXECUTABLE = batalha_naval_aventureiro

# Arquivo fonte principal
SRCFILE = batalha_naval_aventureiro.c

# ==================== REGRAS DE COMPILAÇÃO ====================

# Alvo padrão (compilação simples)
all: $(EXECUTABLE)

# Regra para gerar o executável
# Compila o arquivo .c para gerar o executável
$(EXECUTABLE): $(SRCFILE)
	@echo "═══════════════════════════════════════════════════════════"
	@echo "Compilando: $(SRCFILE)"
	@echo "───────────────────────────────────────────────────────────"
	$(CC) $(CFLAGS) -o $(EXECUTABLE) $(SRCFILE)
	@echo "✓ Compilação concluída: $(EXECUTABLE)"
	@echo "═══════════════════════════════════════════════════════════"

# Alvo para compilar e executar
run: $(EXECUTABLE)
	@echo ""
	@echo "═══════════════════════════════════════════════════════════"
	@echo "Executando: $(EXECUTABLE)"
	@echo "═══════════════════════════════════════════════════════════"
	@echo ""
	./$(EXECUTABLE)
	@echo ""
	@echo "═══════════════════════════════════════════════════════════"
	@echo "✓ Programa finalizado"
	@echo "═══════════════════════════════════════════════════════════"
	@echo ""

# Alvo para limpar arquivos compilados
clean:
	@echo "Removendo arquivos compilados..."
	@rm -f $(EXECUTABLE)
	@rm -f *.o
	@echo "✓ Limpeza concluída"

# Alvo para reconstruir (clean + all)
rebuild: clean all

# Alvo para compilação com debug (informações adicionais)
debug: CFLAGS += -g -O0
debug: clean $(EXECUTABLE)
	@echo "✓ Compilação de debug concluída (com símbolos de debug)"

# Alvo para compilação otimizada
release: CFLAGS += -O2
release: clean $(EXECUTABLE)
	@echo "✓ Compilação otimizada concluída"

# Marca os alvos como "phony" (não são arquivos reais)
.PHONY: all run clean rebuild debug release

# =====================================================================
# FIM DO MAKEFILE
# =====================================================================
