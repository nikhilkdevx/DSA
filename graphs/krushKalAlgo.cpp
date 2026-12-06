// Used for Cycle Detection and for mst

#include<iostream>
#include<vector>
using namespace std;

class Edge{
    public:
    int u;
    int v;
    int wt;

    Edge(int u , int v,int wt){
        this->u = u;
        this->v = v;
        this->wt = wt;
    }
};

class Graph{
    public:
    vector<Edge>edges;
    int V;

    Graph(int V){
        this->V = V;
    }

    void addEdge(int u ,int v,int wt){
        edges.push_back(Edge(u,v,wt));
    }
};

int main(){

}