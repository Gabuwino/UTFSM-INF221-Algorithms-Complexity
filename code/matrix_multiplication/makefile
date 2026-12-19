CXX = g++
CXXFLAGS = -O2 -std=c++17
MATRIX_BIN = matrix_multiplication

PYTHON = python3

.PHONY: all clean run

all: run

# Compilar el binario dentro de data/
$(MATRIX_BIN): matrix_multiplication.cpp | data/measurements
	$(CXX) $(CXXFLAGS) $< -o data/measurements/$(MATRIX_BIN)

# Ejecutar el binario y generar gráficos
run: $(MATRIX_BIN)
	@echo "Ejecutando multiplicación de matrices..."
	(cd data/measurements && ./$(MATRIX_BIN))
	@echo "Generando gráficos de matrices..."
	$(PYTHON) scripts/plot_generator.py
	@echo "Matrices completado."

# Crear carpetas necesarias si no existen
data/measurements:
	mkdir -p data/measurements

# Limpiar binario y archivos generados
clean:
	rm -f data/measurements/$(MATRIX_BIN)
	rm -rf data/plots/*
