#include <iostream>
#include <vector>
#include <list>
#include<queue>
#include<algorithm>
#include<stack>
using namespace std;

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

class Graph{
    public:
    vector<Edge>edges;
    int n;
    vector<int>par;
    vector<int>rank;
    Graph(int n){
        this->n = n;

        for(int i = 0;i<n;i++){
            par.push_back(i);
            rank.push_back(0);
        }
    }

    void addEdge(int u ,int v,int wt){
        edges.push_back(Edge(u,v,wt));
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
        if(rank[a] == rank[b]){
            par[parB] = parA;
            rank[parA]++;
        } else if(rank[a] > rank[b]){
            par[parB] = parA; 
        } else {
            par[parA] = parB; 
        }
    }

    void krushKals(){
        sort(edges.begin(),edges.end(),[](Edge &a,Edge &b){return a.wt < b.wt;});
        int minCost = 0;
        int count = 0;
        for(int i = 0;i<edges.size() && count < n-1 ;i++){
            int parA = find(edges[i].u);
            int parB = find(edges[i].v);
            if(par[parA] != par[parB]){
                unionByRank(edges[i].u,edges[i].v);
                minCost += edges[i].wt;
                count++;
            }
        }
    
        cout << "The Min Cost For this Graph is : " << minCost << endl;
    }
};
// class Graph{
//     int V;
//     list<pair<int,int>>* l;
//     bool undir;
//     public:
//     Graph(int V,bool undir=true){
//         this->V = V;
//         l = new list<pair<int,int>> [V];
//         this->undir = undir;
//     }

//     void addEdge(int u,int v,int wt){
//         l[u].push_back(make_pair(v,wt)); // u--->v
//         if(undir){
//             l[v].push_back(make_pair(u,wt));
//         }
//     }

//     void prims(int src){
//         priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
//         vector<bool>mst(V,false);
//         pq.push(make_pair(0,src));
//         int ans = 0;

//         while(pq.size() > 0){
//             int u = pq.top().second;
//             int wt = pq.top().first;
//             pq.pop();

//             if(!mst[u]){
//                 mst[u] = true;
//                 ans += wt;
//                 list<pair<int,int>> neighbours = l[u];
//                 for(pair<int,int> n : neighbours ){
//                     int v = n.first;
//                     int currWt = n.second;
//                     pq.push(make_pair(currWt,v));
//                 }
//             }
//         }
//         cout << "The MST of This graph is : " << ans << endl;
//     }
// };
    // Travsersals

//     void bfs(){
//         queue<int>q;
//         vector<bool>vis(V,false);
//         q.push(0);
//         vis[0] = true;

//         while(q.size() > 0){
//             int u = q.front();
//             q.pop();
//             cout << u << " ";

//             list<int>neighbours = l[u];
//             for(int v : neighbours){
//                 if(!vis[v]){
//                     vis[v] = true;
//                     q.push(v);
//                 }
//             }
//         }
//     }

//     void dfsHelper(vector<bool> &vis,int u){
//         vis[u] = true;
//         cout << u << " ";

//         list<int> neighbours = l[u];
//         for(int v : neighbours){
//             if(!vis[v]){
//                 dfsHelper(vis,v);
//             }
//         }
//     }

//     void dfs(int u){
//         vector<bool>vis(V,false);
//         dfsHelper(vis,u);
//     }

//     bool hasPathHelper(int src,int dest, vector<bool>&vis,queue<int> &q){
//         // if(src == dest){
//         //     return true;
//         // }
//         // vis[src] = true;
//         // list<int>neighbours = l[src];
//         // for(int v : neighbours){
//         //     if(!vis[v]){
//         //         if(hasPathHelper(v,dest,vis)){
//         //             return true;
//         //         };
                
//         //     }
//         // }

//         // return false;

//         if(src == dest){
//             return true;
//         }
        
//         q.push(src);
//         vis[src] = true;
        
//         while(q.size() > 0){
//             int u = q.front();
//             q.pop();

//             if(u == dest){
//                 return true;
//             }
            
//             list<int>neighbours = l[u];
//             for(int v : neighbours){
//                 if(!vis[v]){
//                     vis[v] = true;
//                     q.push(v);
                    
//                 }
//             }

//         }
//         return false;


//     }

//     bool hasPath(int src ,int dest){
//         vector<bool>vis(V,false);
//         queue<int>q;
//         return hasPathHelper(src,dest,vis,q);
//     }

//     int isBipartiteHelper(int src,int parent,vector<bool> &vis,int &count){
//         vis[src] = true;
//         list<int>neighbours = l[src];
//         for(int v : neighbours){
//             if(!vis[v]){
//                 if(isBipartiteHelper(v,src,vis,count) != 0){
//                     return ++count;
//                 }
//             } else {
//                 if(v != parent){
//                     return ++count;
//                 }
//             }
//         }
//         return count;
//     }

//     int isBipaprtite(){
//         vector<bool> vis(V,false);
//         int count = 0;
//         isBipartiteHelper(0,-1,vis,count);
//         if(count % 2 == 0){
//         cout << "Is Bipartite Graph" << endl;
//         }
//         else{
//             cout << "Not Bipartite Graph" << endl;
//         }
//         return count;
//     }

//     bool cycleDirHelper(int src,vector<bool> &vis,vector<bool> &recPath){
//         vis[src] = true;
//         recPath[src] = true;
//         list<int>neighbours = l[src];
//         for(int v : neighbours){
//             if(!vis[v]){
//                 if(cycleDirHelper(v,vis,recPath)){
//                     return true;
//                 }
//             } else {
//                 if(recPath[v]){
//                     return true;
//                 }
//             }
//         }
//         recPath[src] = false;
//         return false;
//     }

//     bool cycleDir(){
//         vector<bool>vis(V,false);
//         vector<bool>recPath(V,false);
//         for(int i = 0;i<V;i++){
//             if(!vis[i]){
//                 if(cycleDirHelper(i,vis,recPath)){
//                     return true;
//                 }
//             }
//         }
//         return false;
  
//     }

//     // bool isBiparptiteGraph(){ // Graph coloring Method
//     //     vector<int>colors(V,-1);
//     //     queue<int>q;
//     //     q.push(0);
//     //     colors[0] = 0;
//     //     while(q.size() > 0) {
//     //         int curr = q.front();
//     //         q.pop();
//     //         list<int>neighbours = l[curr];

//     //         for(int v : neighbours){
//     //             if(colors[v] == -1){
//     //                 colors[v] = !colors[curr];
//     //                 q.push(v);
//     //             } else {
//     //                 if(colors[curr] == colors[v]){
//     //                     return false;
//     //                 }
//     //             }
//     //         }
//     //     }
//     //     return true;
//     // }

//     void allPathHelper(int src,int dest,vector<bool>&vis,string &path){
//         vis[src] = true;
//         path.push_back(src);
//         if(src == dest){
//             for(int node : path){
//                 cout << node << " ";
//             }
//             cout << endl;
//         } else {
//             for(int v : l[src]){
//                 if(!vis[v]){
//                     allPathHelper(v,dest,vis,path);
//                 }
//             }
//         }
//         path.pop_back();
//         vis[src] = false;
//     }

//     void allPath(int src,int dest){
//         vector<bool>vis(V,false);
//         string path = "";
//         allPathHelper(src,dest,vis,path);
//     }

//     void topoHelper(int src,vector<bool>&vis, stack<int>&s){
//         vis[src] = true;
//         list<int>neighbours = l[src];
//         for(int v : neighbours){
//             if(!vis[v]){
//                 topoHelper(v,vis,s);
//             }
//         }
//         s.push(src);
//     }

//     void topologicalSorting(){
//         vector<bool>vis(V,false);
//         stack<int>s;
//         for(int i = 0;i<V;i++){
//             if(!vis[i]){
//                 topoHelper(i,vis,s);
//             }
//         }
//         while(!s.empty()){
//             cout << s.top() << " ";
//             s.pop();
//         }
//     }
    
//     // Revising kahn's Algo
//     void calcIndeg(vector<int>&indeg){
//         for(int i = 0;i<indeg.size();i++){
//             list<int>neighbours = l[i];
//             for(int v : neighbours){
//                 indeg[v]++;
//             }
//         }
//     }

//     void topoSort2(){
//         vector<int>indeg(V,0);
//         queue<int>q;
//         calcIndeg(indeg);
//         for(int i = 0;i<V;i++){
//             if(indeg[i] == 0){
//                 q.push(i);
//             }
//         }

//         while(q.size() > 0){
//             for(int i = 0;i<V;i++){
//                 int curr = q.front();
//                 cout << curr << " ";
//                 q.pop();
//                 list<int>neighbours = l[curr];
//                 for(int v : neighbours){
//                     indeg[v]--;
//                     if(indeg[v] == 0){
//                     q.push(v);
//                     }
//                 }
//             }
//         }

//     }

    
// };

// // Revising Dijkstra's Algo
// void dijkstra(vector<vector<Edge>> graph,int src,int V){
//     priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
//     vector<int>dist(V,INT_MAX);
//     pq.push(make_pair(0,src));
//     dist[src] = 0;

//     while (pq.size() > 0){
//         int u = pq.top().second;
//         pq.pop();
//         vector<Edge>edges = graph[u];
//         for(auto e : edges){
//             if(dist[e.v] > dist[u] + e.wt){
//                 dist[e.v] = dist[u] + e.wt;
//                 pq.push(make_pair(dist[e.v],e.v));
//             }
//         }
//     }

//     for(int d : dist){
//         cout << d << " ";
//     }
//     cout << endl;
// }

// // Revising BellMan's Ford Algo
// void bellman(vector<vector<Edge>> graph,int src,int V){
//     vector<int>dist(V,INT_MAX);
//     dist[src] = 0;

//     for(int i = 0;i<V-1;i++){
//         for(int u = 0;u<V;u++){
//             for(auto e : graph[u]){
//                 if(dist[u] != INT_MAX && dist[e.v] > dist[u] + e.wt){
//                     dist[e.v] = dist[u] + e.wt;
//                 }
//             }
//         }
//     }

//     for(auto d : dist){
//         cout << d << " ";
//     }
//     cout << endl;
// };

int main(){
    Graph graph(4);
    graph.addEdge(0,1,10);
    graph.addEdge(0,2,15);
    graph.addEdge(0,3,30);
    graph.addEdge(1,3,40);
    graph.addEdge(2,3,50);
    graph.krushKals();
    return 0;
}