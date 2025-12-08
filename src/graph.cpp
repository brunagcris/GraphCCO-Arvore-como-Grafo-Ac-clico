#include "../include/graph.h"
#include <cmath>
#include <fstream>
#include <queue>
#include <limits>
#include <sstream>
#include <functional>
#include <algorithm>

Graph::Graph(){}

void Graph::ensure_adj_size(int n){
    if((int)m_adj.size() < n) m_adj.resize(n);
}

int Graph::add_node(double x,double y,double radius,double flow){
    int id = (int)m_nodes.size();
    m_nodes.emplace_back(id,x,y);
    m_nodes.back().radius = radius;
    m_nodes.back().flow = flow;
    ensure_adj_size(id+1);
    return id;
}

void Graph::add_edge(int u,int v){
    double dx = m_nodes[u].x - m_nodes[v].x;
    double dy = m_nodes[u].y - m_nodes[v].y;
    double len = std::sqrt(dx*dx+dy*dy);
    m_edges.emplace_back(u,v,len);
    int eidx = (int)m_edges.size()-1;
    ensure_adj_size(std::max(u,v)+1);
    m_adj[u].push_back(v);
    m_adj[v].push_back(u);
    // resistance proxy: length / r^4 (avoid div by zero)
    double r = std::max(1e-6, m_nodes[u].radius);
    double r2 = std::max(1e-6, m_nodes[v].radius);
    m_edges[eidx].resistance = len / (std::pow((r+r2)/2.0,4));
}

const std::vector<Node>& Graph::nodes() const { return m_nodes; }
const std::vector<Edge>& Graph::edges() const { return m_edges; }
const std::vector<std::vector<int>>& Graph::adj() const { return m_adj; }

std::vector<int> Graph::bfs(int start) const{
    std::vector<int> order;
    if(start<0 || start >= (int)m_nodes.size()) return order;
    std::vector<char> vis(m_nodes.size(),0);
    std::queue<int>q; q.push(start); vis[start]=1;
    while(!q.empty()){
        int u=q.front(); q.pop(); order.push_back(u);
        for(int v: m_adj[u]) if(!vis[v]){ vis[v]=1; q.push(v);}    
    }
    return order;
}

std::vector<int> Graph::dfs(int start) const{
    std::vector<int> order;
    if(start<0 || start >= (int)m_nodes.size()) return order;
    std::vector<char> vis(m_nodes.size(),0);
    std::function<void(int)> go = [&](int u){ vis[u]=1; order.push_back(u); for(int v: m_adj[u]) if(!vis[v]) go(v); };
    go(start);
    return order;
}

std::vector<int> Graph::dijkstra(int start,int goal) const{
    int n = (int)m_nodes.size();
    const double INF = std::numeric_limits<double>::infinity();
    std::vector<double> dist(n,INF);
    std::vector<int> prev(n,-1);
    using P = std::pair<double,int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    dist[start]=0; pq.push({0,start});
    while(!pq.empty()){
        auto [d,u]=pq.top(); pq.pop(); if(d>dist[u]) continue;
        if(u==goal) break;
        for(int v: m_adj[u]){
            // find resistance for edge (u,v)
            double w = 1.0; // default
            for(auto &e: m_edges) if((e.u==u && e.v==v) || (e.u==v && e.v==u)){ w = e.resistance; break; }
            if(dist[v] > dist[u] + w){ dist[v] = dist[u] + w; prev[v]=u; pq.push({dist[v],v}); }
        }
    }
    std::vector<int> path;
    if(dist[goal]==INF) return path;
    for(int cur=goal; cur!=-1; cur=prev[cur]) path.push_back(cur);
    std::reverse(path.begin(), path.end());
    return path;
}

bool Graph::export_dot(const std::string &path) const{
    std::ofstream f(path);
    if(!f) return false;
    f << "graph G {\n";
    f << "node [shape=circle, fixedsize=true, width=0.1];\n";
    for(auto &n: m_nodes){
        f << n.id << " [label=\""<<n.id<<"\", pos=\""<<n.x<<","<<n.y<<"\", width="<< (n.radius*50.0) <<"] ;\n";
    }
    for(auto &e: m_edges){
        f << e.u << " -- " << e.v << " [penwidth="<< std::max(0.1, (double)e.length*100.0) <<"] ;\n";
    }
    f << "}\n";
    return true;
}

bool Graph::export_vtk(const std::string &path) const{
    std::ofstream f(path);
    if(!f) return false;
    // legacy VTK POLYDATA
    f << "# vtk DataFile Version 3.0\nGraphCCO\nASCII\nDATASET POLYDATA\n";
    f << "POINTS "<< m_nodes.size() <<" float\n";
    for(auto &n: m_nodes) f << n.x << " " << n.y << " 0\n";
    // lines
    int nlines = (int)m_edges.size();
    int total_ints = 0;
    for(auto &e: m_edges) total_ints += 3; // 2 indices + 1 count
    f << "LINES "<< nlines <<" "<< total_ints <<"\n";
    for(auto &e: m_edges){ f << 2 << " " << e.u << " " << e.v << "\n"; }
    // point data: radius
    f << "POINT_DATA "<< m_nodes.size() <<"\nSCALARS radius float 1\nLOOKUP_TABLE default\n";
    for(auto &n: m_nodes) f << n.radius << "\n";
    return true;
}

bool Graph::export_nodes_csv(const std::string &path) const{
    std::ofstream f(path);
    if(!f) return false;
    f << "id,x,y,radius,flow\n";
    for(auto &n: m_nodes) f << n.id<<","<<n.x<<","<<n.y<<","<<n.radius<<","<<n.flow<<"\n";
    return true;
}

void Graph::set_node_radius(int id, double r){
    if(id<0 || id >= (int)m_nodes.size()) return;
    m_nodes[id].radius = r;
}

void Graph::set_node_flow(int id, double f){
    if(id<0 || id >= (int)m_nodes.size()) return;
    m_nodes[id].flow = f;
}
