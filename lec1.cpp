#include<iostream>
#include<unordered_map>
#include<list>
using namespace std;
unordered_map<int, list<int> >adjlist;
class Graph{
    
    public:
    

    void addEdge(int u, int v, bool direction){
        //direction 0 ->undirected
        //direction 1 ->  directed
        if(direction == 0){
            adjlist[u].push_back(v);
            adjlist[v].push_back(u);
        }
        else{
            //directed edge
            adjlist[u].push_back(v);
        }
    }

    
};

void printadjList(int n){
        for(auto i : adjlist){
            cout<< i.first<<":";
            cout<<"{";
            for(auto j: i.second){
            cout<<j<<",";
            }
            cout<<"}"<<endl;
        }
    }

int main(){
    Graph g;
    g.addEdge(0,1,1);
    g.addEdge(0,2,1);
    g.addEdge(1,2,1);
    g.addEdge(2,3,1);
    
    int n = 4;
    printadjList(n);
    


    return 0;
}