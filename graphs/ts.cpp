// Topological Sorting
// Used for Only directed graph , acyclic graph
// Also Called DAG (Directed Acyclic Graph)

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

    void topologicalSortingHelper(vector<bool>&vis,int src,stack<int> &s){
        vis[src] = true;
        list<int>neighbours = l[src];
        for(int v: neighbours){
            if(!vis[v]){
                topologicalSortingHelper(vis,v,s);
            }
        }
        s.push(src);
    }

    void topologicalSorting(){
        vector<bool>vis(V,false);
        stack<int>s;
        for(int i = 0 ;i<V;i++){
            if(!vis[i]){
                topologicalSortingHelper(vis,i,s);
            } 
        }
        while(s.size() > 0){
            cout << s.top() << " ";
            s.pop();

        }
    };
};

int main(){
    // DAG
    Graph graph(6,false);
    graph.addEdge(2,3);
    graph.addEdge(3,1);
    graph.addEdge(4,0);
    graph.addEdge(4,1);
    graph.addEdge(5,0);
    graph.addEdge(5,2);
    graph.topologicalSorting();
    return 0;
}