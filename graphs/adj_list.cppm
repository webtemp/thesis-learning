export module adj_list;

import std;
import adj_matrix;
import graph_types;

export namespace adj_list{

  std::vector<std::vector<int>> gen_adj_list(int v_size = -1, const bool directed = false, const bool complete = false) {
    if (v_size < 0) v_size = graphs::rand_int(5,100);
    if (v_size > 10000) v_size = 10000;

    graphs::AdjacencyList adj(v_size);

    for (int i = 0; i < v_size; i++) {
      for (int j = (directed ? 0 : i + 1); j < v_size; j++) {
        if (i == j) continue;
        if (complete || graphs::rand_int(0, 1) == 1) {
          adj[i].push_back(j);
          if (!directed) {
            adj[j].push_back(i);
          }
        }
      }
    }

    return adj;
  }

  graphs::WeightedAdjacencyList gen_weighted_adj_list(int v_size = -1, const bool directed = false, const bool complete = false) {
    if (v_size < 0) v_size = graphs::rand_int(5,100);
    if (v_size > 10000) v_size = 10000;

    graphs::WeightedAdjacencyList adj(v_size);

    for (int i = 0; i < v_size; i++) {
      for (int j = (directed ? 0 : i + 1); j < v_size; j++) {
        if (i == j) continue;
        if (complete || graphs::rand_int(0, 1) == 1) {
          int random_weight = graphs::rand_int(1, 100);
          adj[i].push_back({j, random_weight});

          if (!directed) {
            adj[j].push_back({i, random_weight});
          }
        }
      }
    }

    return adj;
  }

  graphs::AdjacencyList to_list(const graphs::AdjacencyMatrix &matrix) {
    graphs::AdjacencyList adj_list(matrix.size());

    for (int i = 0; i < std::ssize(matrix); i++) {
      for (int j = 0; j < std::ssize(matrix[i]); j++) {
        if (matrix[i][j] != graphs::INF) {
          adj_list[i].push_back(j);
        }
      }
    }

    return adj_list;
  }

  graphs::WeightedAdjacencyList to_weighted_list(const graphs::AdjacencyMatrix &matrix) {
    graphs::WeightedAdjacencyList adj_list(matrix.size());

    for (int i = 0; i < std::ssize(matrix); i++) {
      for (int j = 0; j < std::ssize(matrix[i]); j++) {
        if (matrix[i][j] != graphs::INF) {
          adj_list[i].push_back({j, matrix[i][j]});
        }
      }
    }

    return adj_list;
  }
}
