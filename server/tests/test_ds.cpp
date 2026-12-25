#include "ds/grid2d.hpp"
#include "ds/stack.hpp"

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

    // Toggle check
    uint8_t flipped = (grid.get(2, 5) == 0) ? 1 : 0;
    grid.set(2, 5, flipped);
    assert(grid.get(2, 5) == 0);

    // Bounds checks
    assert(grid.in_bounds(0, 0) == true);
    assert(grid.in_bounds(3, 15) == true);
    assert(grid.in_bounds(-1, 0) == false);
    assert(grid.in_bounds(4, 0) == false);
    assert(grid.in_bounds(0, 16) == false);

    // Out-of-bounds get/set must throw std::out_of_range
    bool caught = false;
    try {
        grid.get(4, 0);
    } catch (const out_of_range&) {
        caught = true;
    }
    assert(caught);

    // Clear resets all cells
    grid.set(1, 1, 1);
    grid.set(3, 10, 1);
    grid.clear(0);
    assert(grid.get(1, 1) == 0);
    assert(grid.get(3, 10) == 0);

    cout << "  [PASS] grid2d\n";
}

void test_stack() {
    //  empty stack checks
    Stack<int> s;
    assert(s.empty() == true);
    assert(s.size() == 0);

    // LIFO push / top / pop order
    s.push(10);
    s.push(20);
    s.push(30);
    assert(s.empty() == false);
    assert(s.size() == 3);
    assert(s.top() == 30);

    s.pop();
    assert(s.top() == 20);
    assert(s.size() == 2);

    // empties the stack
    s.clear();
    assert(s.empty() == true);
    assert(s.size() == 0);

    //Pop and  top on empty stack must throw out_of_range
    bool caughtPop = false;
    try {
        s.pop();
    } catch (const out_of_range&) {
        caughtPop = true;
    }
    assert(caughtPop);

    bool caughtTop = false;
    try {
        s.top();
    } catch (const out_of_range&) {
        caughtTop = true;
    }
    assert(caughtTop);

    // Real scenario: Undo/Redo a drum cell toggle
    struct CellEdit {
        int r;
        int c;
        uint8_t old_val;
        uint8_t new_val;
    };

    Grid2D<uint8_t> grid(4, 16, 0);
    Stack<CellEdit> undoStack;
    Stack<CellEdit> redoStack;

    // User turns ON cell (1, 4)
    grid.set(1, 4, 1);
    undoStack.push({1, 4, 0, 1});
    redoStack.clear();
    assert(grid.get(1, 4) == 1);

    // user clicks Undo: cell goes back to 0
    CellEdit e = undoStack.top();
    undoStack.pop();
    grid.set(e.r, e.c, e.old_val);
    redoStack.push(e);
    assert(grid.get(1, 4) == 0);

    // User clicks Redo: cell goes back to 1
    CellEdit r = redoStack.top();
    redoStack.pop();
    grid.set(r.r, r.c, r.new_val);
    undoStack.push(r);
    assert(grid.get(1, 4) == 1);

    cout << "  [PASS] stack\n";
}

int main() {
    cout << "[test_ds] Running LoopRoom data structure tests...\n";
    test_grid2d();
    test_stack();
    cout << "[test_ds] All active tests passed!\n";
    return 0;
}
