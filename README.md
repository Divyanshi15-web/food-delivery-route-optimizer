# Food Delivery Route Optimization System

A route optimization engine that finds the fastest delivery path using Dijkstra's Algorithm with a min-heap priority queue, integrated with a MySQL relational database.

## What it does
- MySQL schema models users, orders, restaurants, delivery agents, and a road network graph (`graph_edges`)
- The graph (nodes, edges, travel time, direction) is exported from MySQL as a CSV
- A C++ program reads that CSV, builds the graph, and runs Dijkstra's Algorithm with a min-heap priority queue to compute the fastest route between any two points
- The result (path and total time) is written back to a CSV, closing the loop with the database

## Tech stack
- MySQL (schema, joins, aggregate queries, indexing)
- C++ (Dijkstra's Algorithm, `priority_queue` min-heap, file I/O)

## Files
- `schema.sql` — full database schema and seed data
- `queries.sql` — analytical queries (orders, revenue, top items, live tracking)
- `dijkstra_router.cpp` — reads `graph_edges.csv`, computes shortest path by time
- `graph_edges.csv` — example road network data (9 edges, 6 nodes)
- `route_result.csv` — sample output

## How to run
1. Import `schema.sql` into MySQL to recreate the database
2. Compile: `g++ -std=c++17 dijkstra_router.cpp -o dijkstra_router`
3. Run: `./dijkstra_router` and enter a source and destination node ID