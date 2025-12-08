#define _USE_MATH_DEFINES
#include <iostream>
#include <random>
#include <cmath>
#include <string>
#include <sstream>
#include <limits>
#include <algorithm>
#include "../include/graph.h"

// Calcula resistência de Poiseuille: R = (8 * mu * L) / (pi * r^4)
double poiseuille_resistance(double length, double radius, double viscosity) {
    const double pi = M_PI;
    return (8.0 * viscosity * length) / (pi * std::pow(radius, 4));
}

// Calcula custo total da árvore (soma das resistências ponderadas)
double calculate_tree_cost(const Graph& G, double viscosity) {
    double total_cost = 0.0;
    const auto& nodes = G.nodes();
    for(const auto& e : G.edges()) {
        double r_avg = (nodes[e.u].radius + nodes[e.v].radius) / 2.0;
        double resist = poiseuille_resistance(e.length, r_avg, viscosity);
        total_cost += resist * e.length; // custo = resistência × comprimento
    }
    return total_cost;
}

int main(int argc,char** argv){
    int N = 5;
    unsigned seed = 12345;
    std::string outprefix = "data/tree";
    
    // Parâmetros do PDF
    const double Q_perf = 8.33e-6;        // m3/s (vazão de perfusão)
    const double r_perf = 0.050;          // m (raio do domínio)
    const double gamma = 3.0;             // expoente de Murray
    const double viscosity = 3.6e-3;      // Pa.s (viscosidade do sangue)
    const double P_perf = 1.33e4;         // Pa (pressão de perfusão ~100 mmHg)
    const double P_term = 7.98e3;         // Pa (pressão terminal ~60 mmHg)
    const int N_con = 20;                 // candidatos testados por terminal
    const int N_toss = 10;                // tentativas de posicionamento
    const double fator = 0.95;            // fator de redução (não usado nesta versão)

    for(int i=1;i<argc;i++){
        std::string s = argv[i];
        if(s=="-n" && i+1<argc) { N = atoi(argv[++i]); }
        else if(s=="-seed" && i+1<argc) { seed = (unsigned)atoi(argv[++i]); }
        else if(s=="-o" && i+1<argc) { outprefix = argv[++i]; }
    }

    Graph G;
    // Raiz na origem com raio inicial pequeno
    int root = G.add_node(0.0,0.0,0.001,Q_perf);

    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> ud(0.0,1.0);

    double Q_term = Q_perf / double(N);

    std::cout << "=== CCO Algorithm - Parâmetros do PDF ===\n";
    std::cout << "Q_perf = " << Q_perf << " m3/s\n";
    std::cout << "r_perf = " << r_perf << " m\n";
    std::cout << "gamma = " << gamma << "\n";
    std::cout << "viscosidade = " << viscosity << " Pa.s\n";
    std::cout << "N_con = " << N_con << " (candidatos por terminal)\n";
    std::cout << "N_toss = " << N_toss << " (tentativas por candidato)\n";
    std::cout << "Gerando " << N << " terminais...\n\n";

    for(int i=0;i<N;i++){
        std::cout << "--- Terminal " << (i+1) << "/" << N << " ---\n";
        
        double best_cost = std::numeric_limits<double>::infinity();
        double best_x = 0, best_y = 0;
        int best_parent = -1;
        
        // N_toss: tentar múltiplas posições
        for(int toss=0; toss<N_toss; toss++){
            // Sorteia ponto uniformemente no círculo
            double u = ud(rng);
            double r = r_perf * std::sqrt(u);
            double theta = ud(rng) * 2.0*M_PI;
            double x_candidate = r * std::cos(theta);
            double y_candidate = r * std::sin(theta);
            
            // N_con: testar conexão com N_con nós mais próximos
            const auto &nodes = G.nodes();
            std::vector<std::pair<double, int>> distances;
            
            for(const auto &n: nodes){
                double dx = n.x - x_candidate;
                double dy = n.y - y_candidate;
                double dist = std::hypot(dx, dy);
                distances.push_back({dist, n.id});
            }
            
            // Ordena por distância e pega os N_con mais próximos
            std::sort(distances.begin(), distances.end());
            int test_count = std::min(N_con, (int)distances.size());
            
            for(int c=0; c<test_count; c++){
                int parent_id = distances[c].second;
                
                // Cria cópia temporária do grafo para testar conexão
                // (simplificado: apenas calcula custo incremental)
                double parent_x = nodes[parent_id].x;
                double parent_y = nodes[parent_id].y;
                double conn_length = distances[c].first;
                
                // Raio terminal estimado
                double r_term = 0.001 * std::pow(Q_term/1e-6, 1.0/gamma);
                
                // Custo incremental (simplificado): resistência da nova conexão
                double resist_new = poiseuille_resistance(conn_length, r_term, viscosity);
                double cost = resist_new * conn_length;
                
                // Escolhe o melhor candidato (menor custo)
                if(cost < best_cost){
                    best_cost = cost;
                    best_x = x_candidate;
                    best_y = y_candidate;
                    best_parent = parent_id;
                }
            }
        }
        
        // Adiciona o melhor terminal encontrado
        double r_term = 0.001 * std::pow(Q_term/1e-6, 1.0/gamma);
        int tid = G.add_node(best_x, best_y, r_term, Q_term);
        
        if(best_parent == -1) best_parent = root;
        G.add_edge(best_parent, tid);
        
        // Atualiza raio do nó pai com Lei de Murray
        double r_child = G.nodes()[tid].radius;
        double r_parent = G.nodes()[best_parent].radius;
        double r_new = std::pow(std::pow(r_parent,gamma) + std::pow(r_child,gamma), 1.0/gamma);
        G.set_node_radius(best_parent, r_new);
        
        std::cout << "  Melhor posição: (" << best_x << ", " << best_y << ")\n";
        std::cout << "  Conectado ao nó: " << best_parent << "\n";
        std::cout << "  Custo: " << best_cost << "\n";
    }

    // Cálculo de estatísticas finais
    double total_cost = calculate_tree_cost(G, viscosity);
    std::cout << "\n=== Estatísticas Finais ===\n";
    std::cout << "Número de nós: " << G.nodes().size() << "\n";
    std::cout << "Número de arestas: " << G.edges().size() << "\n";
    std::cout << "Custo total da árvore: " << total_cost << "\n";
    
    // Atualiza resistências nas arestas usando Poiseuille
    for(auto& e : const_cast<std::vector<Edge>&>(G.edges())) {
        const auto& nodes = G.nodes();
        double r_avg = (nodes[e.u].radius + nodes[e.v].radius) / 2.0;
        e.resistance = poiseuille_resistance(e.length, r_avg, viscosity);
    }

    // exports
    std::string dotpath = outprefix + ".dot";
    std::string vtkpath = outprefix + ".vtk";
    std::string csvpath = outprefix + "_nodes.csv";
    G.export_dot(dotpath);
    G.export_vtk(vtkpath);
    G.export_nodes_csv(csvpath);

    std::cout << "\n=== Arquivos Gerados ===\n";
    std::cout << "DOT (Graphviz): " << dotpath << "\n";
    std::cout << "VTK (ParaView): " << vtkpath << "\n";
    std::cout << "CSV (dados): " << csvpath << "\n";
    std::cout << "\nParâmetros: N=" << N << " r_perf=" << r_perf << " gamma=" << gamma << " seed=" << seed << "\n";
    return 0;
}
