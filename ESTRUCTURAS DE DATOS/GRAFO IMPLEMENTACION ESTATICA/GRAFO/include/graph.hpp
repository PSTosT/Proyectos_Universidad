#ifndef __GRAPH_H__
#define __GRAPH_H__
#include <string>

class Graph{
private:
    class Vertex {
    public:
        bool exist = false;
        std::string label;
    };
    class Edge{
    public:
        bool exist = false;
        float weight = 1;
    };

    Vertex vertexes[1024];

    Edge edges[1024][1024];

    bool directed = true;

    bool weighted = true;

    void copyAll(const Graph&);

    int getIndex(const std::string&) const;

public:
    Graph();

    Graph(const Graph&);

    bool isEmpty() const;

    bool isFull() const;

    bool isDirected() const;

    bool isWeighted() const;

    void setDirected(const bool&);

    void setWeighted(const bool&);

    std::string toString() const;

    void addVertex(const std::string&);

    void del(const std::string&);

    void addEdge(const std::string&,const std::string&, const float& w = 1);

    void delEdge(const std::string&,const std::string&);

    void clear();

    Graph& operator = (const Graph&);

};
#endif // __GRAPH_H__