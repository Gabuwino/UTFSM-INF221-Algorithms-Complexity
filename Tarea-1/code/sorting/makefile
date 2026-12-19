CXX = g++
CXXFLAGS = -O2 -std=c++17
SORT_BIN = sorting

PYTHON = python3

.PHONY: all clean run

all: run

# Compilar el binario dentro de data/measurements
$(SORT_BIN): sorting.cpp | data/measurements
	$(CXX) $(CXXFLAGS) $< -o data/measurements/$(SORT_BIN)

# Ejecutar el binario y generar gráficos
run: $(SORT_BIN)
	@echo "Ejecutando sorting..."
	./data/measurements/$(SORT_BIN)
	@echo "Generando gráficos de sorting..."
	$(PYTHON) scripts/plot_generator.py
	@echo "Sorting completado."

# Crear carpetas necesarias si no existen
data/measurements:
	mkdir -p data/measurements

# Limpiar binario y archivos generados
clean:
	rm -f data/measurements/$(SORT_BIN)
	rm -rf data/plots/*
