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
    bool undir;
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

    bool undirCycleHelper(int node,vector<bool>&vis,int par){
        vis[node] = true;
        for(auto x : l[node]){
            if(!vis[x]){
                if(undirCycleHelper(x,vis,node)){
                    return true;
                }
            } else {
                if(par != x){
                    return true;
                }
            }
        }
        return false;  
    }

    bool dirCycleHelper(int node,vector<bool>&vis,vector<bool>&recPath){
        vis[node] = true;
        recPath[node] = true;

        for(auto x : l[node]){
            if(!vis[x]){
                if(dirCycleHelper(x,vis,recPath)){
                    return true;
                }
            } else {
                if(recPath[x]){
                    return true;
                }
            }
        }
        recPath[node] = false;
        return false;
    }

    bool isBipaprtiteGraphHelper(int node){
        queue<int>q;
        vector<int>color(V,-1);  
        q.push(node);
        color[node] = 0;
        while(!q.empty()){
            int curr = q.front();
            q.pop();
            for(auto x : l[curr]){
                if(color[x] == -1){
                    color[x] = !color[curr];
                    q.push(x);
                } else {
                    if(color[curr] == color[x]){
                        return false;
                    }
                } 
            }
        }
        return true;
    }

    void allPathHelper(int src,int dest, vector<int>&path,vector<bool>&vis){
        if(src == dest){
            for(int i = 0;i<path.size();i++){
                cout << path[i] << " ";
            }
            cout << dest << endl;
            return;
        }
        vis[src] = true;
        path.push_back(src);
        for(auto x : l[src]){
            if(!vis[x]){
                allPathHelper(x,dest,path,vis);
            }
           
        }
        vis[src] = false;
        path.pop_back();

    }

    void topoHelper(vector<bool>&vis,int node,stack<int>&s){
        vis[node] = true;
        for(auto x : l[node]){
            if(!vis[x]){
                topoHelper(vis,x,s);
            }
        }
        s.push(node);
    }

    void calcIndegree(vector<int>&count){
        for(int i = 0;i<V;i++){
            for(auto x : l[i]){
                count[x]++;
            }
        }
    }

    public:
    Graph(int V,bool undir=true){
        this->V = V;
        this->undir = undir;
        l = new list<int>[V];
    }
    
    void addEdge(int u,int v){
        l[u].push_back(v);
        if(undir){
            l[v].push_back(u);
        }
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

    // Cycles In Graph
    bool isCycleUndir(){
        vector<bool>vis(V,false);
        for(int i = 0;i<V;i++){
            if(!vis[i]){
                if(undirCycleHelper(i,vis,-1)){
                    return true;
                }
            }
        }
        return false;
    }

    bool isCycleDir(){
        vector<bool>vis(V,false);
        vector<bool>recPath(V,false);
        for(int i = 0;i<V;i++){
            if(!vis[i]){
                if(dirCycleHelper(i,vis,recPath)){
                    return true;
                }
            }
        }
        return false;
    }

    // Biparptite Graph

    bool isBipartiteGraph(){
        for(int i = 0;i<V;i++){
            if(!isBipaprtiteGraphHelper(i)){
                return false;
            } 
        }
        return true;
    }

    // AllPath Problem

    void allPath(int src,int dest){
       vector<int>path;
       vector<bool>vis(V,false);
       allPathHelper(src,dest,path,vis);
        
    }     

    // Topo Sort [Only Works in DAGs]
    void topoSorting(){
        vector<bool>vis(V,false);
        stack<int>s;
        for(int i = 0;i<V;i++){
            if(!vis[i]){
                topoHelper(vis,i,s);
            }
        }
        while(!s.empty()){
            cout << s.top() << " ";
            s.pop();
        }
        cout << endl;
    }

    //Kahn's Algo [For TopoSorting and Cycle Detect.]
    void topoByKhan(){
        vector<int>count(V,0);
        calcIndegree(count);
        queue<int>q;
        for(int i = 0 ; i<V;i++){
            if(count[i] == 0){
                q.push(i);
            }
        }

        while(!q.empty()){
            int curr = q.front();
            q.pop();
            cout << curr << " ";
            for(auto x : l[curr]){
                count[x]--;
                if(count[x] == 0){
                    q.push(x);
                }
            }
        }
        cout << endl;
    }

};


// Dijkstra Algo
class Edge{
    public:
    int u;
    int v;
    int wt;
    
    Edge(int u,int v,int wt){
        this->u = u;
        this->v = v;
        this->wt = wt;
    }

   
};
    void dijkshtraAlgo(int src,vector<vector<Edge>>graph){
        int n = graph.size();
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
        vector<int>dist(n,INT_MAX);
        pq.push(make_pair(0,src));
        dist[src] = 0;

        while (!pq.empty()){
            int u = pq.top().second;
            pq.pop();

            for(auto e : graph[u]){
                if(dist[e.v] > dist[u] + e.wt){
                    dist[e.v] = dist[u] + e.wt;
                    pq.push(make_pair(dist[e.v],e.v));
                }
            }
        }

        for(auto d : dist){
            cout << d << " ";
        }
        cout << endl;

    }

    void bellManFord(vector<vector<Edge>>graph,int src){
        int n = graph.size();
        vector<int>dist(graph.size(),INT_MAX);
        dist[src] = 0;

        for(int i = 0;i<n-1;i++){
            for(int u = 0;u<n;u++){
                for(auto e : graph[u]){
                    if(dist[e.v] > dist[u] + e.wt){
                        dist[e.v] = dist[u] + e.wt;
                    }
                }
            }
        }

        for(auto d : dist){
            cout  << d << " ";
        }
        cout << endl;

    }

    void primsAlgo(int src,vector<vector<Edge>>graph){
    int n = graph.size();
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
    vector<bool>vis(n,false);
    pq.push(make_pair(0,src));
    int ans = 0;
    while(!pq.empty()){
        int u = pq.top().second;
        int wt = pq.top().first;
        pq.pop();
        if(vis[u]){
            continue;
        }
        ans += wt;
        vis[u] = true;
        for(auto x : graph[u]){
            if(!vis[x.v]){
                pq.push(make_pair(x.wt,x.v));
            }
        }
    }
    cout << "The Min Cost of This graph can be " << ans << endl;
}

// Disjoint Set
class DisjointSet{
    public:
    int n;
    vector<int>par;
    vector<int>rank;
    vector<Edge>edges;

    DisjointSet(int n){
        this->n = n;
        for(int i = 0;i<n;i++){
            par[i] = i;
            rank.push_back(0);
        }
    }

    int find(int x){
       if(par[x] == x){
            return x;
       } 
       return par[x] = find(par[x]);
    }  

    void unionByRank(int a,int b){
        int parA = find(a);
        int parB = find(b);
        if(parA == parB){
            return;
        }
        if(rank[parA] == rank[parB]){
            par[parB] = parA;
            rank[parA]++;
        } else if(rank[parA] > rank[parB]){
            par[parB] = parA;
        } else {
            par[parA] = parB;
        }
    }

    

    void addEdge(int u,int v,int wt){
        edges.push_back(Edge(u,v,wt));
    }

    void kruskals(){
        sort(edges.begin(),edges.end(),[](Edge &a,Edge &b){
            return a.wt < b.wt;
        });
        int minCost = 0;
        int count = 0;
        for(int i = 0;i<edges.size() && count < n-1;i++){
            Edge e = edges[i];
            int parU = find(e.u);
            int parV = find(e.v);
            if(parU != parV){
                unionByRank(parU,parV);
                minCost += e.wt;
                count++;
            }

        }
        cout << "min  cost " << minCost << endl;
    }
};

//KrushKalAlgo

int main(){
    DisjointSet graph(4);
    graph.addEdge(0,1,10);
    graph.addEdge(0,2,15);
    graph.addEdge(0,3,30);
    graph.addEdge(1,3,40);
    graph.addEdge(2,3,50);
    graph.kruskals();  
    return 0;
}