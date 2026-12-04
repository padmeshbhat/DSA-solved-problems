class Solution {
public:
    vector<pair<int,long long>>adj[100100];
    long long dist[100100];
    int vis[100100];
    long long ways[100100];
    const int MOD=1e9+7;
    void dij(int sc,int n){
        for(int i=0;i<n;i++){
            dist[i]=1e18;
            vis[i]=0;
            ways[i]=0;
        }
        dist[sc]=0;
        ways[sc]=1;
        priority_queue<pair<long long,int>>pq;
        pq.push({0,sc});
        while(!pq.empty()){
            auto fs =pq.top();
            pq.pop();
            int node=fs.second;
            if(vis[node]==1){
                continue;
            }
            vis[node]=1;
            for(auto v:adj[node]){
                int neigh=v.first;
                int time=v.second;
                if(dist[neigh]>dist[node]+time){
                    dist[neigh]=dist[node]+time;
                    ways[neigh]=ways[node];
                    pq.push({-dist[neigh],neigh});
                }
                else if(dist[neigh]==dist[node]+time){
                    ways[neigh]=(ways[neigh]+ways[node])%MOD;
                }
            }


        }
    }
    int countPaths(int n, vector<vector<int>>& roads) {
         for(int i=1;i<=n;i++) {
            adj[i].clear();
        }

        for(auto v : roads) {

            int a = v[0];
            int b = v[1];
            int c = v[2];

            adj[a].push_back({b,c});
            adj[b].push_back({a,c});
        }
        dij(0,n);
        return ways[n-1];

    }
};