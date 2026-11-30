
class Solution {
public:

    vector<pair<int,int>> adj[100100];

    long long dist[100100];
    long long vis[100100];

    void dij(int sc, int n) {

        for(int i=1;i<=n;i++){
            dist[i]=1e18;
            vis[i]=0;
        }

        dist[sc]=0;

        priority_queue<pair<long long,int>>pq;

        pq.push(make_pair(0,sc));

        while(!pq.empty()){

            auto fs=pq.top();
            pq.pop();

            int node=fs.second;

            if(vis[node]==1){
                continue;
            }

            vis[node]=1;

            for(auto v:adj[node]){

                int neigh=v.first;
                int wt=v.second;

                if(dist[neigh]>dist[node]+wt){

                    dist[neigh]=dist[node]+wt;

                    pq.push(make_pair(-dist[neigh],neigh));
                }
            }
        }
    }

    int networkDelayTime(vector<vector<int>>& times, int n, int k) {

        for(int i=1;i<=n;i++){
            adj[i].clear();
        }

        for(auto v:times){

            int a=v[0];
            int b=v[1];
            int c=v[2];

            adj[a].push_back({b,c});
        }

        dij(k,n);

        long long ans=0;

        for(int i=1;i<=n;i++){

            if(dist[i]==1e18){
                return -1;
            }
            else{
                ans=max(ans,dist[i]);
            }
        }

        return ans;
    }
};
