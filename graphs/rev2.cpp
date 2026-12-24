#include <iostream>
#include <vector>
#include <list>
#include<queue>
#include<algorithm>
#include<stack>
#include<unordered_map>
using namespace std;

// Adjacency List
class Graph{
    int V;
    list<int> *l;
    public:
    Graph(int V){
        this->V = V;
        l = new list<int>[V];
    }
    
    void addEdge(int u,int v){
        l[u].push_back(v);
        l[v].push_back(u);
    }

    void print(){
        for(int i = 0;i<V;i++){
            cout << i << ": ";
            for(auto x : l[i]){
                cout << x << " ";
            }
            cout << endl;
        }
        
    }

    void BFS(){
        queue<int>q;
        vector<bool>visited(V,false);
        q.push(0);
        visited[0] = true;
        while(!q.empty()){
            int curr = q.front();
            q.pop();
            cout << curr << " ";
            for(auto x : l[curr]){
                if(!visited[x]){
                    visited[x] = true;
                    q.push(x);
                }
            }
        }
    }

    void DFSHelper(int node,vector<bool>&vis){
        vis[node] = true;
        cout << node << " "; 
        for(auto x : l[node]){
            if(!vis[x]){
                DFSHelper(x,vis);
            }
            
        }
    }

    void DFS(){
        vector<bool>vis(V,false);
        for(int i = 0;i<V;i++){
            if(!vis[i]){
                DFSHelper(i,vis);
            }
            
        }
    }

    void isPath(int src,int dest){

    }

};

int main(){
    Graph graph(7);
    graph.addEdge(0,1);
    graph.addEdge(0,2);
    graph.addEdge(1,3);
    graph.addEdge(2,4);
    graph.addEdge(3,5);
    graph.addEdge(3,4);
    graph.addEdge(4,5);
    graph.addEdge(5,6);
    graph.isPath(0,5);
    return 0;
}