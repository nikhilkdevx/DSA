// Minimum Spanning tree --> used for connected all the nodes with all edges connected with taking min edges to connect all the nodes and also its total edge weight should also be minimum.
// It Can only be applied in Connected graph,edge weighted , and undirected graph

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

    void primsAlgo(int src){
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
        vector<bool>mst(V,false);

        pq.push(make_pair(0,src));

        int ans = 0;

        while (pq.size() > 0)
        {
            int u = pq.top().second;
            int wt = pq.top().first;
            pq.pop();

            if(!mst[u]){
                mst[u] = true;
                ans += wt;
                list<pair<int,int>> neighbours = l[u];
                for(pair<int,int>n : neighbours){
                    int v = n.first;
                    int currWt = n.second;
                    pq.push(make_pair(currWt,v));
                }
            }
        }
        cout << "final Cost of MST = " << ans << endl;
    
    }
    // Print Edge and Store that also by own
    
};

int main(){
    Graph graph(4);
    graph.addEdge(0,1,10);
    graph.addEdge(0,2,15);
    graph.addEdge(0,3,30);
    graph.addEdge(1,3,40);
    graph.addEdge(2,3,50);
    graph.primsAlgo(0);
}