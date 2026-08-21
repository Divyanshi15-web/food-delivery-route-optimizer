#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
#include <limits>
#include <string>
#include <algorithm>
using namespace std;

struct Edge {
    int to;
    double weight;
};

int main() {
    // Reads graph_edges.csv from the same folder as this program
    ifstream file("graph_edges.csv");
    if (!file.is_open()) {
        cerr << "ERROR: Could not open graph_edges.csv. "
             << "Make sure it's in the same folder as this program." << endl;
        return 1;
    }

    vector<vector<Edge>> adj; // adjacency list, sized dynamically
    int maxNodeId = -1;

    // First pass: read all rows into memory, track max node id
    struct RawEdge { int from, to; double weight; bool bidir; };
    vector<RawEdge> rawEdges;

    string line;
    bool firstLine = true;
    while (getline(file, line)) {
        if (firstLine) { firstLine = false; continue; } // skip header row
        if (line.empty()) continue;

        stringstream ss(line);
        string edgeIdStr, fromStr, toStr, weightStr, bidirStr;
        getline(ss, edgeIdStr, ',');
        getline(ss, fromStr, ',');
        getline(ss, toStr, ',');
        getline(ss, weightStr, ',');
        getline(ss, bidirStr, ',');

        int from = stoi(fromStr);
        int to = stoi(toStr);
        double weight = stod(weightStr);
        bool bidir = (stoi(bidirStr) == 1);

        rawEdges.push_back({from, to, weight, bidir});
        maxNodeId = max({maxNodeId, from, to});
    }
    file.close();

    adj.resize(maxNodeId + 1);
    for (auto &e : rawEdges) {
        adj[e.from].push_back({e.to, e.weight});
        if (e.bidir) {
            adj[e.to].push_back({e.from, e.weight});
        }
    }

    cout << "Loaded " << rawEdges.size() << " edges, "
         << (maxNodeId + 1) << " nodes from graph_edges.csv" << endl;

    // Ask user for source and destination
    int source, destination;
    cout << "Enter source node id: ";
    cin >> source;
    cout << "Enter destination node id: ";
    cin >> destination;

    if (source > maxNodeId || destination > maxNodeId || source < 0 || destination < 0) {
        cerr << "ERROR: Node id out of range. Valid range is 0 to " << maxNodeId << endl;
        return 1;
    }

    // Dijkstra using min-heap priority queue
    vector<double> dist(maxNodeId + 1, numeric_limits<double>::infinity());
    vector<int> parent(maxNodeId + 1, -1);
    priority_queue<pair<double,int>, vector<pair<double,int>>, greater<>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        pair<double,int> top_pair = pq.top();
double d = top_pair.first;
int u = top_pair.second;
        pq.pop();
        if (d > dist[u]) continue;

        for (auto &edge : adj[u]) {
            double newDist = dist[u] + edge.weight;
            if (newDist < dist[edge.to]) {
                dist[edge.to] = newDist;
                parent[edge.to] = u;
                pq.push({newDist, edge.to});
            }
        }
    }

    if (dist[destination] == numeric_limits<double>::infinity()) {
        cout << "No path found from " << source << " to " << destination << endl;
        return 0;
    }

    // Reconstruct path
    vector<int> path;
    for (int at = destination; at != -1; at = parent[at]) {
        path.push_back(at);
    }
    reverse(path.begin(), path.end());

    cout << "\nShortest path (by time): ";
    for (size_t i = 0; i < path.size(); i++) {
        cout << path[i];
        if (i != path.size() - 1) cout << " -> ";
    }
    cout << "\nTotal time: " << dist[destination] << " minutes" << endl;

    // Write result to file for MySQL import
    ofstream outFile("route_result.csv");
    outFile << "source,destination,total_time,path\n";
    outFile << source << "," << destination << "," << dist[destination] << ",\"";
    for (size_t i = 0; i < path.size(); i++) {
        outFile << path[i];
        if (i != path.size() - 1) outFile << "->";
    }
    outFile << "\"\n";
    outFile.close();
    cout << "\nResult written to route_result.csv" << endl;

    return 0;
}