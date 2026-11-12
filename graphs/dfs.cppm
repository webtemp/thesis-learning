export module dfs;

import std;
import graph_types;

namespace graphs {
  // std::vector<bool>, not BoolVector: GCC bug https://gcc.gnu.org/bugzilla/show_bug.cgi?id=128681
  void visit(const AdjacencyList &graph, const int start, IntVector &order, std::vector<bool> &visited) {
    visited[start] = true;
    order.push_back(start);

    for(auto &neighbour : graph[start]) {
      if (!visited[neighbour]) {
        visit(graph, neighbour, order, visited);
      }
    }
  }
}

export namespace graphs {
  IntVector dfs(const AdjacencyList &graph, const int start) {
    IntVector order;
    BoolVector visited (graph.size(), false);

    visit(graph, start, order, visited);

    return order;
  }
}
