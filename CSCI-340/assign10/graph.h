/**
 
  Syed Mohammed Ibaad Ul Haq

 section-2
 
 
  This file contains the implementation of the Graph class, which includes various
  methods for querying and manipulating directed graphs. It also implements several
  graph algorithms, such as depth-first search, breadth-first search, topological
  sort, and Dijkstra's shortest path algorithm.
 */
 
#ifndef NIU_CSCI340_GRAPH_H
#define NIU_CSCI340_GRAPH_H

#include "graph.decl.h"
#include <queue>
#include <stack>
#include <iostream>
#include <stack>
#include <queue>
#include <set>
#include <algorithm>

size_t Graph::nvertices() const {
  return vertices.size();
}
// returns the number of edges in the graph
size_t Graph::nedges() const { 
  return edges.size();
}
// assigns new vertices and edges to the graph
void Graph::assign(const std::vector<std::string> & vertices, const std::vector<GraphEdge> & edges) {
  
  // clear the graph data
  this->vertices.clear();
  this->v_lut.clear();
  this->edges.clear();

  this->vertices = vertices;
  this->edges = edges;
  
  for (size_t i = 0; i < this->vertices.size(); ++i)
    this->v_lut[this->vertices[i]] = i;
}

// checks if an edge exists between two vertices
bool Graph::edge_exists(size_t origin, size_t destination) const {
  for (const auto& edge : edges)
    if (edge.origin == origin && edge.destination == destination)
      return true;
  return false;
}

// returns the weight of the edge between two vertices, or INFINITY if it doesn't exist
double Graph::edge_weight(size_t origin, size_t destination) const {
  for (const auto& edge : edges)
    if (edge.origin == origin && edge.destination == destination)
      return edge.weight;
  return INFINITY;
}
// returns the undirected adjacency list for a vertex
std::vector<AdjListEdge> Graph::undirected_adjacency_list(size_t vertex) const {
  std::vector<AdjListEdge> AdjList;
  for (const auto& edge : edges) {
    if (edge.origin == vertex)
      AdjList.push_back({edge.destination, edge.weight});
    else if (edge.destination == vertex)
      AdjList.push_back({edge.origin, edge.weight});
  }
  return AdjList;
}
// returns the incoming adjacency list for a vertex
std::vector<AdjListEdge> Graph::in_adjacency_list(size_t vertex) const {
  std::vector<AdjListEdge> AdjList;
  for (const auto& edge : edges)
    if (edge.destination == vertex)
      AdjList.push_back({edge.origin, edge.weight});
  return AdjList;
}
// returns the outgoing adjacency list for a vertex
std::vector<AdjListEdge> Graph::out_adjacency_list(size_t vertex) const {
  std::vector<AdjListEdge> AdjList;
  for (const auto& edge : edges)
    if (edge.origin == vertex)
      AdjList.push_back({edge.destination, edge.weight});
  return AdjList;
}
// returns the weighted adjacency matrix for the graph
std::vector <double> Graph::weighted_adjacency_matrix() const {
  std::vector<double> form_matrix(vertices.size() * vertices.size(), INFINITY);
  for (const auto& edge : edges) {
    size_t index = edge.origin * vertices.size() + edge.destination;
    form_matrix[index] = edge.weight;
  }
  return form_matrix;
}
// returns the unweighted adjacency matrix for the graph
std::vector <bool> Graph::unweighted_adjacency_matrix() const {
  std::vector<bool> form_matrix(vertices.size() * vertices.size(), false);
  for (const auto& edge : edges) {
    size_t index = edge.origin * vertices.size() + edge.destination;
    form_matrix[index] = true;
  }
  return form_matrix;
}
// returns the label of a vertex given its index
std::string Graph::v_label(size_t vertex) const {
  if (vertex < vertices.size())
    return vertices[vertex];
  else
    return "wrong";
}
// returns the index of a vertex given its label
ssize_t Graph::v_index(const std::string &label) const {
  auto iter = v_lut.find(label);
  if (iter != v_lut.end())
    return iter->second;
  else
  return -1;
}
// performs breadth-first search on the graph
template <typename FN>
void Graph::breadth_first(size_t start, FN visitfn, bool connected_only) {
  std::queue<size_t> queue;
  std::set<size_t> visit;

  auto BFS = [&](size_t v) {
    queue.push(v);
    visit.insert(v);
    while (!queue.empty()) {
      size_t current = queue.front();
      queue.pop();
      visitfn(current);
      for (const auto& edge : out_adjacency_list(current)) {
        if (visit.find(edge.vertex) == visit.end()) {
          queue.push(edge.vertex);
          visit.insert(edge.vertex);
        }
      }
    }
  };

  BFS(start);
  
  if (!connected_only)
      for (size_t i = 0; i < vertices.size(); ++i)
        if (visit.find(i) == visit.end())
          BFS(i); 
}
// performs depth-first search on the graph
template <typename FN>
void Graph::depth_first(size_t start, FN visitfn, bool connected_only) {
  std::stack<size_t> stack;
  std::set<size_t> visited;

  auto DFS = [&](size_t v) {
    stack.push(v);
    while (!stack.empty()) {
      size_t current = stack.top();
      stack.pop();

      if (visited.find(current) == visited.end()) {
        visitfn(current);
        visited.insert(current);
        auto adjList = out_adjacency_list(current);
        // sort the adjacency list in descending order of vertex indices
        std::sort(adjList.rbegin(), adjList.rend(),[](const AdjListEdge& a, const AdjListEdge& b) {return a.vertex < b.vertex;});

        for (const auto& edge : adjList)
          if (visited.find(edge.vertex) == visited.end())
            stack.push(edge.vertex);
      }
    }
  };

  DFS(start);
  
  if (!connected_only) {
    for (size_t i = 0; i < vertices.size(); ++i)
      if (visited.find(i) == visited.end())
        DFS(i);
  }
}
// performs topological sort on the graph
std::vector<size_t> Graph::toposort() const {
  std::vector<size_t> in_degree(vertices.size(), 0);
  std::vector<size_t> place;
  std::priority_queue<size_t, std::vector<size_t>, std::greater<size_t>> q;
  size_t count = 0;
// compute the in-degree of each vertex
  for (const auto& edge : edges)
    in_degree[edge.destination]++;
// enqueue vertices with in-degree 0
  for (size_t i = 0; i < in_degree.size(); ++i)
    if (in_degree[i] == 0)
      q.push(i);

  while (!q.empty()) {
    size_t v = q.top();
    q.pop();
    place.push_back(v);
    count++;
    for (const auto& edge : out_adjacency_list(v))
      if (--in_degree[edge.vertex] == 0)
        q.push(edge.vertex);
  }
  
  if (count != vertices.size())
    place.clear();
  return place;
}
// performs Dijkstra's algorithm to find the shortest paths from the given start vertex
std::vector<dijkstra_row> Graph::dijkstra(size_t start) const {
    std::vector<dijkstra_row> result(vertices.size());
    std::priority_queue<std::pair<double, size_t>, std::vector<std::pair<double, size_t>>, std::greater<std::pair<double, size_t>>> pq;

  
    for (size_t i = 0; i < vertices.size(); ++i) {
        result[i].vertex = i;
        result[i].visited = false;
        result[i].shortest_known = INFINITY;
        result[i].came_from = -1;
    }

   
    result[start].shortest_known = 0;

   
    pq.emplace(0, start);

    while (!pq.empty()) {
        size_t u = pq.top().second;
        pq.pop();

        if (result[u].visited)
            continue;

        result[u].visited = true;

        
        for (const auto& edge : out_adjacency_list(u)) {
            size_t v = edge.vertex;
            double weight = edge.weight;

            if (result[v].shortest_known > result[u].shortest_known + weight) {
                result[v].shortest_known = result[u].shortest_known + weight;
                result[v].came_from = u;
                pq.emplace(result[v].shortest_known, v);
            }
        }
    }

  
    for (const auto& edge : edges) {
        if (edge.weight < 0) {
            std::cout << "Error: Dijkstra's algorithm does not support graphs with negative edge weights.\n";
            return {};
        }
    }

    return result;
}

#endif /* NIU_CSCI340_GRAPH_H */


