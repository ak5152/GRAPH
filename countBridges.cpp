#include<iostream>
#include<list>
#include<unordered_map>
#include<stack>
#include<vector>
using namespace std;
class Graph{
    public:
      unordered_map<int, list<int>>adj;
      void addEdge(int u, int v, bool dir){
        if(dir == 0){
          //direction =0 undirected edge
          adj[u].push_back(v);
          adj[v].push_back(u);
        }
        else{
          //direction =1 directed edge
          adj[u].push_back(v);
        }
    }
    void countBridges(int src, int parent, vector<int>&tin, vector<int>&low, unordered_map<int, bool>&vis, int timer){
        timer++;
        vis[src] = true;
        tin[src] = timer;
        low[src] = timer;

        for(auto nbr : adj[src]){
            if(nbr == parent) continue;

            else if(!vis[nbr]){
                countBridges(nbr, src, tin, low, vis, timer);
                //wapas aate samay
                low[src] = min(low[src], low[nbr]);

                //bridge check
                if(tin[src] < low[nbr]){
                    cout<<src<<"-"<<nbr<<endl;
                }
            }

            else{
                //already visited not parent
                //low time ko update kardo
                low[src] = min(low[src], low[nbr]);
            }
        }
    }
};  

int main(){
    Graph g;
    g.addEdge(0, 1, 0);
    g.addEdge(1, 2, 0);
    g.addEdge(0, 2, 0);
    g.addEdge(1, 3, 0);
    g.addEdge(3, 4, 0);
    unordered_map<int, bool>vis;
    int n = 5; 
    int timer = 0;
    int src = 0;
    int parent = -1;
    vector<int>tin(n);
    vector<int>low(n);
    g.countBridges(src, parent, tin, low, vis, timer);
    return 0;
}    