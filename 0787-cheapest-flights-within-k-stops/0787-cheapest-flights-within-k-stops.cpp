
class Solution {
public:

    void dij(int k, int sc,
             vector<vector<pair<int,long long>>>& adj,
             vector<vector<long long>>& dist) {

        dist[sc][0] = 0;

        priority_queue<pair<long long,pair<int,int>>> pq;

        pq.push({0,{sc,0}});

        while(!pq.empty()) {

            auto fs = pq.top();
            pq.pop();

            long long cost = -fs.first;

            int node = fs.second.first;
            int used = fs.second.second;

            if(cost != dist[node][used]) {
                continue;
            }

            for(auto v : adj[node]) {

                int neigh = v.first;
                long long wt = v.second;

                if(used < k+1) {

                    int nextUsed = used+1;

                    long long newCost = cost+wt;

                    if(dist[neigh][nextUsed] > newCost) {

                        dist[neigh][nextUsed] = newCost;

                        pq.push({-newCost,{neigh,nextUsed}});
                    }
                }
            }
        }
    }

    int findCheapestPrice(int n, vector<vector<int>>& flights,
                          int src, int dst, int k) {

        vector<vector<pair<int,long long>>> adj(n);

        vector<vector<long long>> dist(
            n, vector<long long>(k+2,1e18)
        );

        for(auto v : flights) {

            int a = v[0];
            int b = v[1];
            int c = v[2];

            adj[a].push_back({b,c});
        }

        dij(k,src,adj,dist);

        long long ans = 1e18;

        for(int i=0; i<=k+1; i++) {

            ans = min(ans,dist[dst][i]);
        }

        if(ans == 1e18) {
            return -1;
        }

        return (int)ans;
    }
};
