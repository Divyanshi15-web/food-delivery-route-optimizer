#define _USE_MATH_DEFINES
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
#include <limits>
#include <string>
#include <cmath>
#include <algorithm>

using namespace std;

struct Edge { int to; double weight; };
struct Node { double lat, lon; };

double haversine(const Node &a, const Node &b) {
    double R = 6371.0;
    double phi1 = a.lat * M_PI / 180.0;
    double phi2 = b.lat * M_PI / 180.0;
    double dphi = (b.lat - a.lat) * M_PI / 180.0;
    double dlambda = (b.lon - a.lon) * M_PI / 180.0;
    double h = sin(dphi/2)*sin(dphi/2) + cos(phi1)*cos(phi2)*sin(dlambda/2)*sin(dlambda/2);
    return 2 * R * asin(min(1.0, sqrt(h)));
}

int main() {
    ifstream nf("nodes.csv");
    string line; bool first = true;
    vector<Node> nodes;
    while (getline(nf, line)) {
        if (first) { first = false; continue; }
        if (line.empty()) continue;
        stringstream ss(line);
        string idS, latS, lonS;
        getline(ss, idS, ','); getline(ss, latS, ','); getline(ss, lonS, ',');
        nodes.push_back({stod(latS), stod(lonS)});
    }
    nf.close();
    int N = nodes.size();

    ifstream ef("graph_edges.csv");
    first = true;
    vector<vector<Edge>> adj(N);
    int edgeCount = 0;
    while (getline(ef, line)) {
        if (first) { first = false; continue; }
        if (line.empty()) continue;
        stringstream ss(line);
        string eidS, fromS, toS, wS, bS;
        getline(ss, eidS, ','); getline(ss, fromS, ','); getline(ss, toS, ',');
        getline(ss, wS, ','); getline(ss, bS, ',');
        int from = stoi(fromS), to = stoi(toS);
        double w = stod(wS);
        bool bidir = stoi(bS) == 1;
        adj[from].push_back({to, w});
        if (bidir) adj[to].push_back({from, w});
        edgeCount++;
    }
    ef.close();

    double minutesPerKm = 2.0;

    auto dijkstra = [&](int src, int dst, long long &expansions) -> double {
        vector<double> dist(N, numeric_limits<double>::infinity());
        priority_queue<pair<double,int>, vector<pair<double,int>>, greater<>> pq;
        dist[src] = 0; pq.emplace(0, src);
        expansions = 0;
        vector<bool> visited(N, false);
        while (!pq.empty()) {
            auto top = pq.top(); pq.pop(); double d = top.first; int u = top.second;
            if (visited[u]) continue;
            visited[u] = true;
            expansions++;
            if (u == dst) break;
            for (auto &e : adj[u]) {
                if (dist[u] + e.weight < dist[e.to]) {
                    dist[e.to] = dist[u] + e.weight;
                    pq.emplace(dist[e.to], e.to);
                }
            }
        }
        return dist[dst];
    };

    auto astar = [&](int src, int dst, long long &expansions) -> double {
        vector<double> dist(N, numeric_limits<double>::infinity());
        priority_queue<pair<double,int>, vector<pair<double,int>>, greater<>> pq;
        dist[src] = 0;
        double h0 = haversine(nodes[src], nodes[dst]) * minutesPerKm;
        pq.emplace(h0, src);
        expansions = 0;
        vector<bool> visited(N, false);
        while (!pq.empty()) {
            auto top = pq.top(); pq.pop(); double f = top.first; int u = top.second;
            if (visited[u]) continue;
            visited[u] = true;
            expansions++;
            if (u == dst) break;
            for (auto &e : adj[u]) {
                double newDist = dist[u] + e.weight;
                if (newDist < dist[e.to]) {
                    dist[e.to] = newDist;
                    double h = haversine(nodes[e.to], nodes[dst]) * minutesPerKm;
                    pq.emplace(newDist + h, e.to);
                }
            }
        }
        return dist[dst];
    };

    cout << "Loaded " << N << " nodes, " << edgeCount << " edges\n\n";

    vector<pair<int,int>> tests = {{0,34},{2,30},{5,25},{1,33},{3,28},{7,20},{10,32}};
    for (auto &t : tests) {
        long long dExp=0, aExp=0;
        double dDist = dijkstra(t.first, t.second, dExp);
        double aDist = astar(t.first, t.second, aExp);
        cout << "Source " << t.first << " -> Dest " << t.second << ":\n";
        cout << "  Dijkstra: " << dDist << " min, expansions=" << dExp << "\n";
        cout << "  A*:       " << aDist << " min, expansions=" << aExp << "\n";
        if (aExp > 0)
            cout << "  Ratio (Dijkstra/A*): " << (double)dExp/aExp << "x\n";
        cout << "\n";
    }

    return 0;
}