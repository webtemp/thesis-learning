export module ternary_heap;

import std;

export namespace ds {

  template <typename Element, typename Compare = std::less<> >
  void ternary_heap_sift_down(std::span<Element> array, std::size_t parent_index, Compare compare = {}) {
    const std::size_t len = array.size();

    while (parent_index < (len + 1) / 3) { // (len - 2) / 3 is the LAST possible parent
      auto best_index = parent_index;
      const auto left_child = 3 * parent_index + 1;
      const auto middle_child = 3 * parent_index + 2;
      const auto right_child = 3 * parent_index + 3;

      if (left_child < len && compare(array[best_index], array[left_child])) {
        best_index = left_child;
      }

      if (middle_child < len && compare(array[best_index], array[middle_child])) {
        best_index = middle_child;
      }

      if (right_child < len && compare(array[best_index], array[right_child])) {
        best_index = right_child;
      }

      if (best_index == parent_index) {
        break;
      }

      std::swap(array[best_index], array[parent_index]);
      parent_index = best_index;
    }
  }

  template <typename Element, typename Compare = std::less<> >
  void build_ternary_heap(std::span<Element> array, Compare compare = {}) {
    std::size_t parent = (array.size() + 1) / 3;

    while (parent > 0) {
      parent--;
      ternary_heap_sift_down(array, parent, compare);
    }
  }
}
