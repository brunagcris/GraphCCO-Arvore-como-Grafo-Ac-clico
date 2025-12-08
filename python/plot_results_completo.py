#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Script de Visualização para GraphCCO
Plota árvores arteriais geradas pelo algoritmo CCO
"""

import sys
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
from matplotlib.patches import Circle
import os

def plot_tree_2d(csv_path, output_path=None):
    """
    Plota árvore 2D mostrando nós e conexões
    
    Args:
        csv_path: caminho para o arquivo CSV de nós
        output_path: onde salvar a figura (opcional)
    """
    # Ler dados
    df = pd.read_csv(csv_path)
    
    # Criar figura
    fig, ax = plt.subplots(figsize=(12, 10))
    
    # Plotar nós
    # Raiz (nó 0) em vermelho, terminais em azul
    root = df[df['id'] == 0]
    terminals = df[df['id'] != 0]
    
    # Plotar nós com tamanho proporcional ao raio
    scatter_terminals = ax.scatter(terminals['x'], terminals['y'], 
                                   s=terminals['radius']*10000, 
                                   c='dodgerblue', 
                                   alpha=0.6, 
                                   edgecolors='navy',
                                   linewidths=2,
                                   label='Terminais',
                                   zorder=3)
    
    scatter_root = ax.scatter(root['x'], root['y'], 
                             s=root['radius']*10000, 
                             c='crimson', 
                             alpha=0.8,
                             edgecolors='darkred',
                             linewidths=3,
                             marker='*',
                             label='Raiz',
                             zorder=4)
    
    # Adicionar labels nos nós
    for idx, row in df.iterrows():
        ax.text(row['x'], row['y'], str(row['id']), 
               fontsize=8, ha='center', va='center',
               color='white' if row['id'] == 0 else 'black',
               weight='bold',
               zorder=5)
    
    # Tentar plotar arestas lendo o arquivo .dot
    dot_path = csv_path.replace('_nodes.csv', '.dot')
    if os.path.exists(dot_path):
        with open(dot_path, 'r') as f:
            for line in f:
                if '--' in line:
                    parts = line.strip().split()
                    if len(parts) >= 3:
                        try:
                            u = int(parts[0])
                            v = int(parts[2])
                            x_coords = [df[df['id']==u]['x'].values[0], 
                                       df[df['id']==v]['x'].values[0]]
                            y_coords = [df[df['id']==u]['y'].values[0], 
                                       df[df['id']==v]['y'].values[0]]
                            ax.plot(x_coords, y_coords, 'k-', 
                                   linewidth=1.5, alpha=0.5, zorder=1)
                        except:
                            pass
    
    # Desenhar domínio circular (r_perf = 0.05m)
    circle = Circle((0, 0), 0.05, fill=False, edgecolor='gray', 
                   linestyle='--', linewidth=2, alpha=0.3, label='Domínio (r=5cm)')
    ax.add_patch(circle)
    
    # Configurações do plot
    ax.set_xlabel('Posição X (m)', fontsize=12)
    ax.set_ylabel('Posição Y (m)', fontsize=12)
    ax.set_title(f'Árvore Arterial CCO - {len(df)-1} Terminais', fontsize=14, weight='bold')
    ax.legend(loc='upper right', fontsize=10)
    ax.grid(True, alpha=0.3)
    ax.set_aspect('equal')
    ax.axhline(0, color='k', linewidth=0.5, alpha=0.3)
    ax.axvline(0, color='k', linewidth=0.5, alpha=0.3)
    
    plt.tight_layout()
    
    if output_path:
        plt.savefig(output_path, dpi=300, bbox_inches='tight')
        print(f"Figura salva em: {output_path}")
    
    plt.show()


def plot_comparison(csv_paths, labels):
    """
    Plota comparação entre múltiplas árvores
    
    Args:
        csv_paths: lista de caminhos para CSVs
        labels: lista de labels para cada árvore
    """
    fig, axes = plt.subplots(2, 2, figsize=(16, 14))
    axes = axes.flatten()
    
    for idx, (csv_path, label) in enumerate(zip(csv_paths, labels)):
        ax = axes[idx]
        df = pd.read_csv(csv_path)
        
        # Plotar
        root = df[df['id'] == 0]
        terminals = df[df['id'] != 0]
        
        ax.scatter(terminals['x'], terminals['y'], 
                  s=terminals['radius']*8000, 
                  c='dodgerblue', alpha=0.6, edgecolors='navy')
        ax.scatter(root['x'], root['y'], 
                  s=root['radius']*8000, 
                  c='crimson', marker='*', edgecolors='darkred')
        
        # Arestas
        dot_path = csv_path.replace('_nodes.csv', '.dot')
        if os.path.exists(dot_path):
            with open(dot_path, 'r') as f:
                for line in f:
                    if '--' in line:
                        parts = line.strip().split()
                        if len(parts) >= 3:
                            try:
                                u = int(parts[0])
                                v = int(parts[2])
                                x_coords = [df[df['id']==u]['x'].values[0], 
                                           df[df['id']==v]['x'].values[0]]
                                y_coords = [df[df['id']==u]['y'].values[0], 
                                           df[df['id']==v]['y'].values[0]]
                                ax.plot(x_coords, y_coords, 'k-', linewidth=1, alpha=0.4)
                            except:
                                pass
        
        # Domínio
        circle = Circle((0, 0), 0.05, fill=False, edgecolor='gray', 
                       linestyle='--', alpha=0.3)
        ax.add_patch(circle)
        
        ax.set_title(label, fontsize=12, weight='bold')
        ax.set_xlabel('X (m)')
        ax.set_ylabel('Y (m)')
        ax.grid(True, alpha=0.3)
        ax.set_aspect('equal')
    
    plt.tight_layout()
    plt.savefig('data/comparison_trees.png', dpi=300, bbox_inches='tight')
    print("Comparação salva em: data/comparison_trees.png")
    plt.show()


def plot_radius_histogram(csv_paths, labels):
    """Histograma de distribuição de raios"""
    fig, ax = plt.subplots(figsize=(12, 6))
    
    for csv_path, label in zip(csv_paths, labels):
        df = pd.read_csv(csv_path)
        terminals = df[df['id'] != 0]
        ax.hist(terminals['radius']*1000, bins=15, alpha=0.5, label=label, edgecolor='black')
    
    ax.set_xlabel('Raio do Vaso (mm)', fontsize=12)
    ax.set_ylabel('Frequência', fontsize=12)
    ax.set_title('Distribuição de Raios dos Vasos Terminais', fontsize=14, weight='bold')
    ax.legend()
    ax.grid(True, alpha=0.3)
    
    plt.tight_layout()
    plt.savefig('data/radius_histogram.png', dpi=300, bbox_inches='tight')
    print("Histograma salvo em: data/radius_histogram.png")
    plt.show()


if __name__ == '__main__':
    # Uso: python plot_results_completo.py data/compare_5_nodes.csv
    
    if len(sys.argv) > 1:
        csv_path = sys.argv[1]
        output_path = csv_path.replace('_nodes.csv', '_plot.png')
        plot_tree_2d(csv_path, output_path)
    else:
        # Comparação padrão
        csv_paths = [
            'data/compare_5_nodes.csv',
            'data/compare_10_nodes.csv',
            'data/compare_20_nodes.csv',
            'data/compare_64_nodes.csv'
        ]
        labels = ['N=5 terminais', 'N=10 terminais', 'N=20 terminais', 'N=64 terminais']
        
        # Verificar quais arquivos existem
        existing_paths = [p for p in csv_paths if os.path.exists(p)]
        existing_labels = [labels[csv_paths.index(p)] for p in existing_paths]
        
        if existing_paths:
            print(f"Gerando comparação de {len(existing_paths)} árvores...")
            plot_comparison(existing_paths, existing_labels)
            plot_radius_histogram(existing_paths, existing_labels)
        else:
            print("Nenhum arquivo de comparação encontrado.")
            print("Execute primeiro: ./bin/graphcco -n 5 -seed 12345 -o data/compare_5")
