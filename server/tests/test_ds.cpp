#include "ds/grid2d.hpp"

#include <cassert>
#include <cstdint>
#include <iostream>
#include <stdexcept>

using namespace std;

// Add test functions here as each data structure is built.
// Daud: circular_queue, min_heap, hash_table, merge_sort, huffman, DFS
// Abdullah: grid2d, stack, dlist, bst (with traversals), BFS

void test_grid2d() {
    // Default 4x16 drum grid starts all zeros

    Grid2D<uint8_t> grid(4, 16, 0);
    assert(grid.rows() == 4);
    assert(grid.cols() == 16);
    assert(grid.size() == 64);
    assert(grid.get(0, 0) == 0);
    assert(grid.get(3, 15) == 0);

    // Setting a cell updates both get(r, c) and flat raw() buffer
    grid.set(2, 5, 1);
    assert(grid.get(2, 5) == 1);
    assert(grid.raw()[2 * 16 + 5] == 1);

    //  Toggle check
    uint8_t flipped = (grid.get(2, 5) == 0) ? 1 : 0;
    grid.set(2, 5, flipped);
    assert(grid.get(2, 5) == 0);

    // Bounds checks
    assert(grid.in_bounds(0, 0) == true);
    assert(grid.in_bounds(3, 15) == true);
    assert(grid.in_bounds(-1, 0) == false);
    assert(grid.in_bounds(4, 0) == false);
    assert(grid.in_bounds(0, 16) == false);

    // Out of bounds get/set must throw std::out_of_range
    bool caught = false;
    try {
        grid.get(4, 0);
    } catch (const out_of_range&) 
    {
        caught = true;
    }
    assert(caught);

    //  Clear resets all cells
    grid.set(1, 1, 1);
    grid.set(3, 10, 1);
    grid.clear(0);
    assert(grid.get(1, 1) == 0);
    assert(grid.get(3, 10) == 0);

    cout << "  [PASS] grid2d\n";
}

int main() {
    cout << "[test_ds] Running LoopRoom data structure tests...\n";
    test_grid2d();
    cout << "[test_ds] All active tests passed!\n";
    return 0;
}
