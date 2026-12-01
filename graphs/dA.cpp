// Dijkshtra's Algo
#include <iostream>
#include <vector>
#include <list>
#include<queue>
#include<string>
using namespace std;

class Edge{
    public:
    int V;
    int wt;

    Edge(int v,int wt){
        this->V = v;
        this->wt = wt;
    }
}

int main(){
    int V = 6;
    vector<vector<Edge>> graph(V);

    graph[0].push_back(Edge(1,2));
}