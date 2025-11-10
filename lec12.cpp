#include<iostream>
#include<unordered_map>
#include<queue>
#include<list>
using namespace std;

unordered_map<int, list<pair<int,int>> >adjlist;

class Graph{
    public:
    //1st int->U;
    //2nd int->V;
    //3rd int->weight;
    void addEdge(int u, int v, int weight, bool direction){
        //direction 0 ->undirected
        //direction 1 ->  directed
        if(direction == 0){
            adjlist[u].push_back({v,weight});
            adjlist[v].push_back({u,weight});
        }
        else{
            //directed edge
            adjlist[u].push_back({v,weight});
        }
    }

};

void printadjList(int n){
    for(int i= 0; i<n; i++){
        cout<<i<<":";
        cout<<"{";
        list<pair<int,int>>temp = adjlist[i];
        for(auto j:temp){
            cout<<"("<<j.first<<","<<j.second<<")"<<",";
        }
        cout<<"}"<<endl;
    }
};

void bfsTraversal(int src){
    queue<int>q;
    unordered_map<int,bool>visited;

    //initial state
    q.push(src);
    visited[src] = true;

    while(!q.empty()){
        int frontNode = q.front(); q.pop();
        cout<<frontNode<<",";
        
        for(auto neighbour : adjlist[frontNode]){
            int node = neighbour.first;
            int weight = neighbour.second;

            if(!visited[node]){
                q.push(node);
                visited[node] = true;
            }
        }
    }
}

void dfsHelper(int src, unordered_map<int, bool>&visited){
    visited[src] = true;
    cout<<",";

    for(auto nbr:adjlist[src]){
        //nbr ->pair
        //nbr->first => node  nbr->second => weight
        auto node = nbr.first;
        
        if(!visited[node]) dfsHelper(node, visited);
    }
}


void dfs(int n){
    unordered_map<int, bool>visited;
    
    for(int src = 0; src<n; src++){
        if(!visited[src]){
            dfsHelper(src, visited);
        }
    }
}

int main(){
    Graph g;
    g.addEdge(0,1,3,1);
    g.addEdge(0,2,4,1);
    g.addEdge(1,2,1,1);
    g.addEdge(2,3,16,1);

    
    int n = 4;
    printadjList(n);
}