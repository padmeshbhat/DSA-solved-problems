class Solution {
public:
    vector<pair<int,double>>adj[100100];
    double dist[100100];
    int vis[100100];
    void dij(int start_node,int end_node,int n){
        for(int i=0;i<n;i++){
            dist[i]=0.0;
            vis[i]=0;
        }
        priority_queue<pair<double,int>>pq;
        dist[start_node]=1.0;
        pq.push({1.0,start_node});
        while(!pq.empty()){
            auto fs=pq.top();
            pq.pop();
            int node=fs.second;
            
            if(vis[node]==1){
                continue;
            }
            vis[node]=1;
            for(auto v: adj[node]){
                int neigh=v.first;
                double prob=v.second;
                if(dist[neigh] < dist[node]*prob){
                    dist[neigh] = dist[node]*prob;
                    pq.push({dist[neigh],neigh});
                }
            }
        }
        
    }
    double maxProbability(int n, vector<vector<int>>& edges, vector<double>& succProb, int start_node, int end_node) {
       for(int i=0;i<edges.size();i++) {

            int a = edges[i][0];
            int b = edges[i][1];
            double p = succProb[i];

            adj[a].push_back({b,p});
            adj[b].push_back({a,p});
        }
        dij(start_node ,end_node,n);
        return dist[end_node];
    }
    
};