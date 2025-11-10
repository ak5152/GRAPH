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

      void printAdj(int n){
        for(int i=0; i<n; i++){
            cout<<i<<"->{";
            for(auto nbr:adj[i]){
                cout<<nbr<<" ";
            }
            cout<<"}"<<endl;
        }
      }

      void topoSortdfs(int src, unordered_map<int, bool>&vis, unordered_map<int, list<int>>&adj, stack<int>&st){
        vis[src] = true;

         for(auto nbr : adj[src]){
            if(!vis[nbr]){
                topoSortdfs(nbr, vis, adj, st);
            }
         }
         st.push(src);
      }

      void dfs(int src, unordered_map<int, bool>&vis, unordered_map<int, list<int>>&adjNew){
            vis[src] = true;

            for(auto nbr : adjNew[src]){
                 if(!vis[nbr]){
                    dfs(nbr, vis, adjNew);
                 }
            }
        }

      int countScc(int n){
        //calculate topoOrder
        unordered_map<int, bool>vis;
        stack<int>st;
        for (int i = 0; i < n; i++) {
        if (!vis[i]) topoSortdfs(i, vis, adj, st);
      
        }
        //stp2->yaha par topoOrder stack ready hai

        //sare edges reverse karni hai
        unordered_map<int, list<int>>adjNew;

        for(auto i : adj){
            for(auto j : i.second){
                int u = i.first;
                int v = j;
                adjNew[v].push_back(u);
            }
        }
        
        vis.clear();
        int count = 0;
        while(!st.empty()){
            int f = st.top(); st.pop();
            if(!vis[f]){
                dfs(f, vis, adjNew);
                count+=1;
            }
        }

        return count;
      }
};



int main(){
    Graph g;
    g.addEdge(0, 3, 1);
    g.addEdge(3, 2, 1);
    g.addEdge(2, 1, 1);
    g.addEdge(1, 0, 1);
    g.addEdge(2, 4, 1);
    g.addEdge(4, 5, 1);
    g.addEdge(5, 6, 1);
    g.addEdge(6, 4, 1);
    g.addEdge(6, 7, 1);

    

    int n = 8;
     g.printAdj(n);

    int scc = g.countScc(n);

    cout<<scc<<" ";
}