// Topological Sorting
// Used for Only directed graph , acyclic graph
// Also Called DAG (Directed Acyclic Graph)

#include <iostream>
#include <vector>
#include <list>
#include<queue>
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
    return 0;
}