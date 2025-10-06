# ==========================================================
# Makefile - Sistema Bancario em C++
# ==========================================================

# Compilador
CXX = g++

# Flags de compilacao
CXXFLAGS = -Wall -Wextra -std=c++17

# Diretorios
SRC_DIR = .
BUILD_DIR = build
BIN_DIR = bin

# Nome do executavel
TARGET = $(BIN_DIR)/SistemaBancario.exe

# Arquivos fonte e objeto
SRC = $(SRC_DIR)/main.cpp
OBJ = $(BUILD_DIR)/main.o

# ==========================================================
# Regra principal
# ==========================================================
all: create_dirs $(TARGET)

# Cria o executavel
$(TARGET): $(OBJ)
	@echo Compilando e gerando executavel...
	$(CXX) $(OBJ) -o $(TARGET)
	@echo Compilacao concluida com sucesso.

# Compila o codigo-fonte em objeto
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@echo Compilando $< ...
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Cria pastas se nao existirem
create_dirs:
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	@if not exist "$(BIN_DIR)" mkdir "$(BIN_DIR)"

# Limpeza dos arquivos gerados
clean:
	@echo Limpando arquivos compilados...
	@if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"
	@if exist "$(BIN_DIR)" rmdir /S /Q "$(BIN_DIR)"
	@echo Limpeza concluida.

# ==========================================================
# Fim do Makefile
# ==========================================================

