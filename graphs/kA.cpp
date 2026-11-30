// Kahn's Algo
#include <iostream>
#include <vector>
#include <list>
#include<queue>
#include<string>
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

    void addEdge(int u,int v){  // u---v
        l[u].push_back(v);
        l[v].push_back(u);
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

    void calcIndegree(vector<int>indeg){
        for(int i =0;i<V;i++){
            list<int> neigbhours = l[i];
            for(int v : neigbhours){
                indeg[v]++;
            }
        }
    }

    void topoSort2(){ // khan's Algo


    }
};

int main(){
    Graph graph(6,false);
    graph.addEdge(2,3);
    graph.addEdge(3,1);

    graph.addEdge(4,0);
    graph.addEdge(4,1);

    graph.addEdge(5,0);
    graph.addEdge(5,2);

}