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
    
    void DFSHelper(int node,vector<bool>&vis){
        vis[node] = true;
        cout << node << " "; 
        for(auto x : l[node]){
            if(!vis[x]){
                DFSHelper(x,vis);
            }
            
        }
    }

    bool isPathHelper(int src,int dest,vector<bool>&vis){
        if(src == dest){
            return true;
        }
        vis[src] = true;
        for(auto x : l[src]){
            if(!vis[x]){
                if(isPathHelper(x,dest,vis)){
                    return true;
                }
            }
        }
        return false;
    }

    void BFSHelper(int node,vector<bool>&vis){
        queue<int>q;
        q.push(node);
        vis[node] = true;
        while(!q.empty()){
            int curr = q.front();
            q.pop();
            cout << curr << " ";
            for(auto x : l[curr]){
                if(!vis[x]){
                    vis[x] = true;
                    q.push(x);
                }
            }
        }
    }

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
        vector<bool>vis(V,false);
        for(int i = 0;i<V;i++){
            if(!vis[i]){
                BFSHelper(i,vis);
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

    bool isPath(int src,int dest){
        vector<bool>vis(V,false);
        if(isPathHelper(src,dest,vis)){
            return true;
        }
        return false;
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
    graph.BFS();
    
    return 0;
}