#include <vector>
#include <algorithm>
#include <utility>
#include "visualizer.hpp"

// Forward declaration for recursive quicksort to support hooks at each level
template<typename T, typename Visitor = std::nullptr_t>
void quickSortRecursive(std::vector<T>& arr, size_t left, size_t right, 
                        const Visitor& visitor) {
    if (left >= right) {
        return;
    }

    // Visualization hook: before partitioning begins
    if (visitor && !visitor.beforePartition(left, right)) {
        return;  // Allow caller to abort visualization
    }

    // Partition using median-of-three pivot selection for better performance
    size_t mid = left + (right - left) / 2;
    
    // Visualization hook: before pivot selection and swap
    if (visitor && visitor.beforePivotSelection(left, right)) {
        std::swap(arr[left], arr[mid]);
        std::swap(arr[right], arr[std::max(left, right)]);
        
        // Hook after pivot placement
        if (visitor) {
            visitor.afterPivotPlacement(left, mid, right);
        }
    }

    T pivot = arr[right];
    size_t i = left - 1;

    for (size_t j = left; j < right; ++j) {
        if (arr[j] <= pivot) {
            ++i;
            std::swap(arr[i], arr[j]);

            // Visualization hook: after each swap during partitioning
            if (visitor && visitor.afterSwap(i, j)) {
                continue;  // Continue with visualization tracking
            }
        }
    }

    // Place pivot in final position
    std::swap(arr[left + 1], arr[right]);

    // Visualization hook: after partition complete
    if (visitor) {
        visitor.afterPartition(left, right);
    }

    // Recursively sort left and right partitions
    quickSortRecursive(arr, left, i - 1, visitor);
    
    // Hook before recursive call to right partition
    if (visitor && !visitor.beforeRecursion(i + 2, right)) {
        return;  // Allow early termination of visualization
    }

    quickSortRecursive(arr, i + 2, right, visitor);
}

// Main quicksort function that initializes the recursive process
template<typename T>
void quickSort(std::vector<T>& arr, const VisualizerHooks& hooks = {}) {
    if (arr.empty() || arr.size() <= 1) {
        return;
    }

    // Hook: before sorting begins - record initial state
    if (!hooks.beforeSorting(arr)) {
        return;
    }

    quickSortRecursive(arr, 0, static_cast<size_t>(arr.size()) - 1, hooks);

    // Hook: after sorting completes - record final sorted state
    if (hooks) {
        hooks.afterSorting(arr);
    }
}

// Specialization for primitive types with default behavior
template<>
void quickSort<int>(std::vector<int>& arr, const VisualizerHooks& /*unused*/) {
    // Default implementation using std::sort as fallback when no hooks provided
    if (arr.empty() || arr.size() <= 1) return;
    
    size_t mid = arr.size() / 2;
    T pivot = arr[mid];

    for (size_t i = 0, j = arr.size(); i < j;) {
        while (i < j && arr[i] <= pivot) ++i;
        while (j > i && arr[j - 1] >= pivot) --j;
        if (i < j) std::swap(arr[i], arr[--j]);
    }

    quickSort<int>(arr, static_cast<size_t>(0), mid);
}

// Helper function to generate test data for visualization
template<typename T>
std::vector<T> generateTestDataset(size_t size, bool reverse = false) {
    std::vector<T> arr;
    arr.reserve(size);
    
    if (reverse) {
        for (size_t i = 0; i < size; ++i) {
            arr.push_back(static_cast<T>(static_cast<long long>(size) - i));
        }
    } else {
        std::mt19937 gen(42); // Fixed seed for reproducibility
        std::uniform_int_distribution<T> dist(-1000, 1000);
        
        for (size_t i = 0; i < size; ++i) {
            arr.push_back(dist(gen));
        }
    }

    return arr;
}

// Export template instantiations for common types
template void quickSort<int>(std::vector<int>&, const VisualizerHooks&);
template void quickSort<long long>(std::vector<long long>&, const VisualizerHooks&);
template void quickSort<double>(std::vector<double>&, const VisualizerHooks&);

// Export helper functions for external use
inline std::vector<int> generateTestDataset(size_t size = 100) {
    return generateTestDataset<int>(size);
}

inline std::vector<long long> generateLargeTestDataset(size_t size = 1000) {
    return generateTestDataset<long long>(size);
}