#include "graph.hpp"

void Graph::copyAll(const Graph& g){
    for(int i(0); i < 1024; i++){
        this->vertexes[i] = g.vertexes[i];

        for(int j(0); j < 1024; j++){
            this->edges[i][j] = g.edges[i][j];
        }
    }
}

int Graph::getIndex(const std::string& l) const{
    int i(0);

    while(i < 1024){
        if(this->vertexes[i].exist and this->vertexes[i].label == l){
            return i;
        }
        i++;
    }
    return -1;
}

Graph::Graph(){    }

Graph::Graph(const Graph& g){ 
    this->copyAll(g);
   }

bool Graph::isEmpty() const{
    int i(0);

    while(i < 1024){
        if(this->vertexes[i].exist) {
            return false;
        }
        i++;
    }
    return true;
}

bool Graph::isFull() const{
    int i(0);

    while(i < 1024){
        if(!this->vertexes[i].exist) {
            return false;
        }
        i++;
    }
    return true;
}

bool Graph::isDirected() const{
    return this->directed;
}

bool Graph::isWeighted() const{
    return this->weighted;
}

void Graph::setDirected(const bool& d){
    this->directed = d;
}

void Graph::setWeighted(const bool& w){
    this->weighted = w;
}

std::string Graph::toString() const{
    std::string result;

    for(int i(0); i < 1024; i++){
        if(this->vertexes[i].exist){
            result += this->vertexes[i].label;

            for(int j(0);j < 1024; j ++){
                if(this->edges[i][j].exist){
                    result += "->" + this->vertexes[j].label;
                    
                    if(this->isWeighted()){
                        result += ":" + std::to_string(this->edges[i][j].weight);
                    }

                }
            }

            result+= "\n";
        }
    }
    return result;
}

void Graph::addVertex(const std::string& l){
    if(this->isFull() or this->getIndex(l) != -1) {
        return;
    }

    int i(0);
    while(this->vertexes[i].exist){
        i++;
    }

    this->vertexes[i].exist = true;
    this->vertexes[i].label = l;
}

void Graph::del(const std::string& l){
    int idx(this->getIndex(l));

    if(idx == -1){
        return;
    }

    this->vertexes[idx].exist = false;

    for(int i(0); i < 1024; i++){
        this->vertexes[i].exist = false;   

        this->edges[i][idx].exist = false;   
    }
    
}

void Graph::addEdge(const std::string& o,const std::string& d, const float& w){
    int orig(this->getIndex(o));
    int dest(this->getIndex(d));

    if(orig == -1 or dest == -1 or this->edges[orig][dest].exist){
        return;
    }

    this->edges[orig][dest].exist = true;
    this->edges[orig][dest].weight = w;
    
    if(!this->directed){
        this->edges[dest][orig].exist = true;
        this->edges[dest][orig].weight = w;
    }
}

void Graph::delEdge(const std::string& o,const std::string& d){
    int orig(this->getIndex(o));
    int dest(this->getIndex(d));

    if(orig == -1 or dest == -1 ){
        return;
    }

    this->edges[orig][dest].exist = false;
    
    if(!this->directed){
        this->edges[dest][orig].exist = false;
    }


}

void Graph::clear(){
    for(int i(0); i < 1024; i++){
        this->vertexes[i].exist = false;

        for(int j(0); j < 1024; j++){
            this->edges[i][j].exist = false;
        }
    }
}

Graph& Graph::operator = (const Graph& g){
    this->copyAll(g);

    return *this;
}
