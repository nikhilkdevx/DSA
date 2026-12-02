// Minimum Spanning tree --> used for connected all the nodes with all edges connected with taking min edges to connect all the nodes and also its total edge weight should also be minimum.
// It Can only be applied in Connected graph,edge weighted , and directed graph

// Prim's Algo --> used for MST's
#include <iostream>
#include <vector>
#include <list>
#include<queue>
#include<stack>
using namespace std;

class Graph{
    int V;
    list<pair<int,int>>* l;
    bool undir;
    public:
    Graph(int V,bool undir=true){
        this->V = V;
        l = new list<pair<int,int>> [V];
        this->undir = undir;
    }

    void addEdge(int u,int v,int wt){
        l[u].push_back(make_pair(v,wt)); // u--->v
        if(undir){
            l[v].push_back(make_pair(u,wt));
        }
    }

};

int main(){
    Graph graph(4);

    graph.addEdge(0,1,10);
    graph.addEdge(0,2,15);
    graph.addEdge(0,3,30);
    graph.addEdge(1,3,40);
    graph.addEdge(2,3,50);
}