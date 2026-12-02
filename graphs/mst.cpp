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
    list<int>* l;
    bool undir;
    public:
    Graph(int V,bool undir=true){
        this->V = V;
        l = new list<int> [V];
        this->undir = undir;
    }

    void addEdge(int u,int v){
        l[u].push_back(v); // u--->v
        if(undir){
            l[v].push_back(u);
        }
    }

    void print(){
        for(int u = 0;u<V;u++){
            list<int>neighbours = l[u];
            cout << u << ": ";
            for(int v : neighbours){
                cout << v << " ";
            }
            cout << endl;
        }
    }
};

int main(){
    
}