export module adj_matrix;

import std;
import graph_types;

export namespace graphs{

  long long int rand_int(const long long int min, const long long int max) {
    static std::mt19937 mt{std::random_device{}()};
    std::uniform_int_distribution<long long int> flip(min, max);
    return flip(mt);
  }

  auto gen_adj_matrix(int v_size = -1, const bool directed = false, const bool complete = false) {
    if (v_size < 0) v_size = rand_int(5,100);
    if (v_size > 10000) v_size = 10000;

    std::vector<std::vector<int>> matrix(v_size, std::vector<int>(v_size, INF));

    for (int i=0; i<v_size; i++) {
      for(int j=(directed ? 0 : i+1);j<v_size;j++) {
        if(i == j) continue;
        if (complete || rand_int(0, 1) == 1) {
          matrix[i][j] = 1;
          if(!directed) {
            matrix[j][i] = 1;
          }
        }
      }
    }

    return matrix;
  }

  AdjacencyMatrix gen_weighted_adj_matrix(int v_size = -1, const bool directed = false, const bool complete = false) {
    if (v_size < 0) v_size = static_cast<int>(rand_int(5, 100));
    if (v_size > 10000) v_size = 10000;

    AdjacencyMatrix matrix(v_size, std::vector<int>(v_size, INF));

    for (int i = 0; i < v_size; i++) {
      for (int j = (directed ? 0 : i + 1); j < v_size; j++) {
        if (i == j) continue;
        if (complete || rand_int(0, 1) == 1) {
          const int weight = static_cast<int>(rand_int(1, 100));
          matrix[i][j] = weight;
          if (!directed) {
            matrix[j][i] = weight;
          }
        }
      }
    }

    return matrix;
  }

  std::vector<std::vector<int>> adj_matrix(const int v_size, std::span<const std::pair<int, int>> pairs, const bool directed = false) {
    std::vector<std::vector<int>> matrix(v_size, std::vector<int>(v_size, INF));

    for (const auto &pair : pairs) {
      matrix[pair.first][pair.second] = 1;
      if (!directed) {
        matrix[pair.second][pair.first] = 1;
      }
    }

    return matrix;
  }

  AdjacencyMatrix to_matrix(AdjacencyList &adj_list) {
    AdjacencyMatrix matrix(adj_list.size(), std::vector<int>(adj_list.size(), INF));

    for (int i=0; i<adj_list.size(); i++) {
      for (int j=0; j<adj_list[i].size(); j++) {
        matrix[i][adj_list[i][j]] = 1;
      }
    }

    return matrix;
  }

  AdjacencyMatrix to_matrix(const WeightedAdjacencyList &adj_list) {
    AdjacencyMatrix matrix(adj_list.size(), std::vector<int>(adj_list.size(), INF));

    for (int i = 0; i < std::ssize(adj_list); i++) {
      for (const auto &[neighbour, weight] : adj_list[i]) {
        matrix[i][neighbour] = weight;
      }
    }

    return matrix;
  }

}
