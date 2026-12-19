import os
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# Rutas
csv_path = "data/measurements/results.csv"
plots_dir = "data/plots"
os.makedirs(plots_dir, exist_ok=True)

# Leer resultados experimentales
df = pd.read_csv(csv_path)

# Detectar columnas de tiempo (por si hay varios tamaños de matriz)
size_cols = [col for col in df.columns if col.startswith('t')]  # t128, t256, etc.
sizes = [int(col[1:]) for col in size_cols] if size_cols else [1]  # lista de tamaños

# --- Comparación por tamaño de matriz ---
for col in size_cols:
    plt.figure(figsize=(10,6))
    plt.bar(df['algorithm'], df[col].str.replace('us','').astype(int), color='skyblue')
    plt.ylabel('Tiempo (us)')
    plt.title(f'Comparación de tiempos para {col}')
    plt.savefig(f"{plots_dir}/comparison_{col}.png")
    plt.close()

# --- Comparación de memoria ---
plt.figure(figsize=(10,6))
plt.bar(df['algorithm'], df['memory'].str.replace('B','').astype(int), color='salmon')
plt.ylabel('Memoria (bytes)')
plt.title('Comparación de memoria utilizada por los algoritmos')
plt.savefig(f"{plots_dir}/comparison_memory.png")
plt.close()

# --- Gráfico individual de cada algoritmo según n ---
for idx, row in df.iterrows():
    times = [int(row[col].replace('us','')) for col in size_cols]
    plt.figure(figsize=(10,6))
    plt.plot(sizes, times, marker='o', label=row['algorithm'])
    plt.xlabel('Tamaño n')
    plt.ylabel('Tiempo (us)')
    plt.title(f'Tiempos de {row["algorithm"]} según n')
    plt.xticks(sizes, sizes)
    plt.grid(True)
    plt.savefig(f"{plots_dir}/{row['algorithm']}_vs_n.png")
    plt.close()

# --- Gráfico combinado de todos los algoritmos vs n ---
for idx, row in df.iterrows():
    times = [int(row[col].replace('us','')) for col in size_cols]
    plt.plot(sizes, times, marker='o', label=row['algorithm'])

plt.xlabel('Tamaño n')
plt.ylabel('Tiempo (us)')
plt.title('Comparación de algoritmos de Multiplicación de Matrices')
plt.xticks(sizes, sizes)
plt.grid(True)
plt.legend()
plt.savefig(f"{plots_dir}/all_algorithms_vs_n.png")
plt.close()

print(f"Gráficos de matrix multiplication generados en {plots_dir}")
