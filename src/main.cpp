#define _USE_MATH_DEFINES
#include <iostream>
#include <random>
#include <cmath>
#include <string>
#include <sstream>
#include "../include/graph.h"

int main(int argc,char** argv){
    int N = 5;
    unsigned seed = 12345;
    std::string outprefix = "data/tree";
    // defaults from PDF
    const double Q_perf = 8.33e-6; // m3/s
    const double r_perf = 0.050; // m
    const double gamma = 3.0; // expoente de Murray

    for(int i=1;i<argc;i++){
        std::string s = argv[i];
        if(s=="-n" && i+1<argc) { N = atoi(argv[++i]); }
        else if(s=="-seed" && i+1<argc) { seed = (unsigned)atoi(argv[++i]); }
        else if(s=="-o" && i+1<argc) { outprefix = argv[++i]; }
    }

    Graph G;
    // root at origin
    int root = G.add_node(0.0,0.0,0.002,0.0);

    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> ud(0.0,1.0);

    double Q_term = Q_perf / double(N);

    for(int i=0;i<N;i++){
        // sample point uniformly in circle radius r_perf
        double u = ud(rng);
        double r = r_perf * std::sqrt(u);
        double theta = ud(rng) * 2.0*M_PI;
        double x = r * std::cos(theta);
        double y = r * std::sin(theta);
        // terminal radius by scaling law r ~ Q^(1/gamma)
        double r_term = 0.001 * std::pow(Q_term/1e-6, 1.0/gamma);
        int tid = G.add_node(x,y,r_term,Q_term);
        // find nearest existing node (excluding the new node itself)
        const auto &nodes = G.nodes();
        double bestd = 1e9; int best = -1;
        for(auto &n: nodes){
            if(n.id == tid) continue; // skip the node we just added
            double dx = n.x - x; double dy = n.y - y; double d = std::hypot(dx,dy);
            if(d < bestd){ bestd=d; best=n.id; }
        }
        if(best==-1) best=root;
        G.add_edge(best, tid);
        // update radii along connection: simple pairwise Murray update
        double r_child = G.nodes()[tid].radius;
        double r_parent = G.nodes()[best].radius;
        double r_new = std::pow(std::pow(r_parent,gamma) + std::pow(r_child,gamma), 1.0/gamma);
        // set parent radius using Graph setter (avoids const_cast)
        G.set_node_radius(best, r_new);
    }

    // exports
    std::string dotpath = outprefix + ".dot";
    std::string vtkpath = outprefix + ".vtk";
    std::string csvpath = outprefix + "_nodes.csv";
    G.export_dot(dotpath);
    G.export_vtk(vtkpath);
    G.export_nodes_csv(csvpath);

    std::cout << "Generated tree with "<< G.nodes().size() <<" nodes.\n";
    std::cout << "Output: "<< dotpath <<", "<< vtkpath <<", "<< csvpath <<"\n";
    std::cout << "Parameters used: N="<<N<<" r_perf="<<r_perf<<" gamma="<<gamma<<" seed="<<seed<<"\n";
    return 0;
}
