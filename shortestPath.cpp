#include<iostream>
#include<list>
#include<stack>
#include<climits>
#include<queue>
#include<algorithm>
#include<unordered_map>
using namespace std;

class Graph{
    public:
    unordered_map<int, list<pair<int,int>>>adj;
    void addEdge(int u, int v, int wt,  bool direction){
        //direction = 0 means undirected graph
        if(direction==0){
            adj[u].push_back({v,wt});
            adj[v].push_back({u,wt});
        }
        else{
            adj[u].push_back({v,wt});
        }
    }

    // void printAdjList(int n){
    //     for(int i=0; i<n; i++){
    //         cout<<i<<": {";
    //         for(auto j : adj[i]){
    //             cout<<j<<", ";
    //         }
    //         cout<<"}"<<endl;
    //     }
    // }

    // void shortestPathBFS(int src, int dest){
    //     unordered_map<int, bool>vis;
    //     unordered_map<int, int>parent;
    //     queue<int>q;

    //     //initial state
    //     q.push(src);
    //     vis[src] = true;
    //     parent[src] = -1;

    //     while(!q.empty()){
    //         auto f = q.front(); q.pop();
    //         for(auto nbr : adj[f]){
    //             if(!vis[nbr]){
    //                 q.push(nbr);
    //                 vis[nbr] = true;
    //                 parent[nbr] = f;
    //             }
    //         }
    //     }
    //     //Parent Array ready
    //     vector<int>path;
    //     int node = dest;

    //     while(node!=-1){
    //         path.push_back(node);
    //         node = parent[node];
    //     }

    //     //reverse path
    //     reverse(path.begin(), path.end());
        
    //     cout<<"printing path :";
    //     for(auto i : path){
    //         cout<<i<<"->";
    //     }
    //     cout<<endl;
    // }

    void topoSortdfs(int src, unordered_map<int, bool>&visited, stack<int>&ans){
        visited[src] = true;

        for(auto nbr : adj[src]){
            if(!visited[nbr.first]){
                topoSortdfs(nbr.first, visited, ans);
            }
        }
        // while returning store the node in the stack
        // cout<<"pushing"<<src<<endl;
        ans.push(src);
    }

    void shortestPathDFS(int src){
        stack<int>topoOrder;
        unordered_map<int, bool>visited;

        topoSortdfs(src, visited, topoOrder);

        //ab mere pass topoOrder ka stack ready hai
        int n = topoOrder.size();
        vector<int>dist(n, INT_MAX);

        //initial state maintain
        src = topoOrder.top();
        topoOrder.pop();
        dist[src] = 0;
        //src ke neighbour ke minimum distance ko update karo
        
        for(auto nbr : adj[src]){
            //nbr = {a,b};
            //a->node 
            //b->weight
            int node = nbr.first;
            int weightDistance = nbr.second;

            if(dist[src] + weightDistance < dist[node]){
                dist[node] = dist[src] + weightDistance;
            }
        }

        while(!topoOrder.empty()){
            int frontNode = topoOrder.top();  topoOrder.pop();
            for(auto nbr : adj[frontNode]){
            //nbr = {a,b};
            //a->node 
            //b->weight
            int node = nbr.first;
            int weightDistance = nbr.second;

            if(dist[frontNode] + weightDistance < dist[node]){
                dist[node] = dist[frontNode] + weightDistance;
            }
          }
        }

        //printing distance array
        for(auto i : dist){
            cout<<i<<" ";
        }
        cout<<endl;
    }
};


int main(){
  Graph g;

//   g.addEdge(0, 1, 0);
//   g.addEdge(1, 2, 0);
//   g.addEdge(2, 3, 0);
//   g.addEdge(2, 4, 0);
//   g.addEdge(4, 5, 0);
//   g.addEdge(5, 3, 0);

//   int src = 0;
//   int dest = 3;
//   g.printAdjList(6);
//   g.shortestPathBFS(src, dest);

g.addEdge(0, 1, 5, 1);
g.addEdge(0, 2, 13, 1);
g.addEdge(0, 4, 3, 1);
g.addEdge(1, 2, 7, 1);
g.addEdge(1, 4, 1, 1);
g.addEdge(4, 3, 6, 1);
g.addEdge(3, 2, 2, 1);

g.shortestPathDFS(0);

}