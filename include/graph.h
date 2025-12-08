#pragma once
#include <vector>
#include <string>
#include <unordered_map>

struct Node {
    int id;
    double x,y;
    double radius;
    double flow;
    Node(int id_=0,double x_=0,double y_=0):id(id_),x(x_),y(y_),radius(0.0),flow(0.0){}
};

struct Edge {
    int u,v;
    double length;
    double resistance;
    Edge(int u_,int v_,double l_=0.0):u(u_),v(v_),length(l_),resistance(0.0){}
};

class Graph {
public:
    Graph();
    int add_node(double x,double y,double radius=0.0,double flow=0.0);
    void add_edge(int u,int v);
    const std::vector<Node>& nodes() const;
    const std::vector<Edge>& edges() const;
    const std::vector<std::vector<int>>& adj() const;

    // algorithms
    std::vector<int> bfs(int start) const;
    std::vector<int> dfs(int start) const;
    std::vector<int> dijkstra(int start,int goal) const;

    // export
    bool export_dot(const std::string &path) const;
    bool export_vtk(const std::string &path) const;
    bool export_nodes_csv(const std::string &path) const;

    // setters
    void set_node_radius(int id, double r);
    void set_node_flow(int id, double f);

private:
    std::vector<Node> m_nodes;
    std::vector<Edge> m_edges;
    std::vector<std::vector<int>> m_adj;
    void ensure_adj_size(int n);
};
