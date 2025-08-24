#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ld = long double;
#define dbg(x) cout << #x << " = " << x << endl;
#define all(v) v.begin(), v.end()

mt19937 rng((int) chrono::steady_clock::now().time_since_epoch().count());

const int N = 2e5+50;
set<pair<int,int>>adj[N];
set<int>nodes;
int n,m,q;

int have_edge(int u, int v){
    auto x=make_pair(v,-1);
    auto it=adj[u].lower_bound(x);

    if(it==adj[u].end()){
        return 0;
    }
    if((*it).first != v){
        return 0;
    }
    return 1;
}

void delete_edge(int u, int v){
    if(nodes.find(u)==nodes.end() || nodes.find(v)==nodes.end()){
        cout<<"Nao existe esses vertice!"<<endl;
        assert(0);
    }

    if(!have_edge(u,v)){
        cout<<"Nao existe essa aresta!"<<endl;
        assert(0);
    }

    auto x=make_pair(v,-1);
    auto it=adj[u].lower_bound(x);
    adj[v].erase(make_pair(u, (*it).second));
    adj[u].erase(it);
}

int color[N];
int cor=0;
int dijkstra(int s, int t){

    cor++;

    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq; 
    pq.emplace(make_pair(0, s));

    while(pq.size()){
        auto [w,u] = pq.top();
        pq.pop();

        color[u]=cor;

        if(u==t){
            return w;
        }

        for(auto [v,c]:adj[u]){
            if(color[v]==cor)continue;
            pq.emplace(make_pair(c+w,v));
        }
    }
    return -1; 
}  

void test(){
    cin>>m;

    for(int i=0;i<m;i++){ //lendo as arestas
        int u,v,w;
        
        cin>>u>>v>>w;

        if(u==v){
            cout<<"Self loop encontrado"<<endl;
            assert(0);
        }

        adj[u].insert(make_pair(v,w));
        adj[v].insert(make_pair(u,w));
        nodes.insert(u);
        nodes.insert(v);
    }

    cin>>q;
    while(q--){
        int op;
        cin>>op;

        if(op==1){ // adicionar um vertice
            int u;
            cin>>u;
            if(nodes.find(u)!=nodes.end()){
                cout<<"Vertice ja existe!"<<endl;
                assert(0);
            }
            nodes.insert(u);
        }
        else if(op==2){ //adicionar uma aresta
            int u,v,w;
            cin>>u>>v>>w;
            
            if(nodes.find(u) == nodes.end() || nodes.find(v) == nodes.end()){
                cout<<"Vertice nao existe!"<<endl;
                assert(0);
            }

            if(have_edge(u,v)){
                cout<<"Ja existe aresta!"<<endl;
                assert(0);
            }
            adj[u].insert(make_pair(v,w));
            adj[v].insert(make_pair(u,w));
        }
        else if(op==3){//remover um vertice
            int u;
            cin>>u;
            nodes.erase(u);
            for(auto [v,w]:adj[u]){
                    adj[v].erase(make_pair(u,w));
            }
            adj[u].clear();
        }
        else if(op == 4){ //remover uma aresta
            int u,v;
            cin>>u>>v;

            delete_edge(u,v);
        }
        else if(op == 5){ //caminho minimo de U a V
            int u,v;
            cin>>u>>v;
            int c=dijkstra(u,v);
            cout<<c<<"\n";
        }
        else{
            cout<<"Operacao invalida!"<<endl;
            assert(0);
        }
    }
}

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t = 1;
    // cin >> t;
    while(t--){
        test();
    }

    return 0;
}

