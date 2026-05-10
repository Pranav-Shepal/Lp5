#include<iostream>
#include<vector>
#include<stack>
#include<queue>
#include<chrono>
#include<omp.h>

using namespace std;
using namespace chrono;

class Graph{
public:
    int V;
    vector<vector<int>> adj;

    Graph(int v){
        V=v;
        adj.resize(V);
    }

    void addEdge(int u,int v){
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // sequential DFS
    void seqDfs(int start){
        vector<bool>visited(V,false);
        stack<int>s;

        visited[start]=true;
        s.push(start);

        while(s.size()>0){
            int node=s.top();
            s.pop();

            cout<<node<<" ";
            
            for(int negh:adj[node]){
                if(!visited[negh]){
                    visited[negh]=true;
                    s.push(negh);
                }
            }
        }
    }

    // parallel DFS
    void paraDfs(int start){
        vector<bool>visited(V, false);
        stack<int>s;

        visited[start]=true;
        s.push(start);

        while(s.size()>0){
            int node=s.top();
            s.pop();

            cout<<node<<" ";

            #pragma omp parallel for
            for(int i=0;i<adj[node].size();i++){
                int neigh=adj[node][i];

                if(!visited[neigh]){
                    #pragma omp critical
                    {
                        if(!visited[neigh]){
                            visited[neigh]=true;
                            s.push(neigh);
                        }
                    }
                }
            }
        }
    }

    // sequential BFS
    void seqBfs(int start){
        vector<bool>visited(V,false);
        queue<int>q;

        visited[start]=true;
        q.push(start);

        while(q.size()>0){
            int node=q.front();
            q.pop();

            cout<<node<<" ";
            
            for(int negh:adj[node]){
                if(!visited[negh]){
                    visited[negh]=true;
                    q.push(negh);
                }
            }
        }
    }

    // parallel BFS
    void paraBfs(int start){
        vector<bool>visited(V,false);
        queue<int>q;

        visited[start]=true;
        q.push(start);

        while(q.size()>0){
            int node=q.front();
            q.pop();

            cout<<node<<" ";
            
            #pragma omp parallel for
            for(int i=0;i<adj[node].size();i++){
                int negh=adj[node][i];

                if(!visited[negh]){
                    #pragma omp critical
                    {
                        if(!visited[negh]){
                            visited[negh]=true;
                            q.push(negh);
                        }
                    }
                }
            }
        }
    }

};

int main(){
    int V,E;

    cout<<"Enter the no of vertices : ";
    cin>>V;

    Graph g(V);

    cout<<"Enter the no of Edges : ";
    cin>>E;

    for(int i=0;i<E;i++){
        int u,v;
        cout<<"Enter the edge (u v) ";
        cin>>u>>v;
        g.addEdge(u,v);
    }

    cout<<"\n Sequential DFS : ";
    auto start = high_resolution_clock::now();
    g.seqDfs(0);
    auto end = high_resolution_clock::now();
    double t1 = duration<double>(end - start).count();
    cout<<"\nTime "<<t1<<" sec"<<endl;

    cout<<"\nParallel DFS : ";
    start=high_resolution_clock::now();
    g.paraDfs(0);
    end=high_resolution_clock::now();
    double t2=duration<double>(end-start).count();
    cout<<"\nTime "<<t2<<" sec"<<endl;

    cout<<"\nsequential BFS : ";
    start=high_resolution_clock::now();
    g.seqBfs(0);
    end=high_resolution_clock::now();
    double t3=duration<double>(end-start).count();
    cout<<"\nTime "<<t3<<" sec"<<endl;

    cout<<"\nparallel BFS : ";
    start=high_resolution_clock::now();
    g.paraBfs(0);
    end=high_resolution_clock::now();
    double t4=duration<double>(end-start).count();
    cout<<"\nTime "<<t4<<" sec"<<endl;

}