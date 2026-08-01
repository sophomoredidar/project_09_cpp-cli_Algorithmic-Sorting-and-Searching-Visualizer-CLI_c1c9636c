#include <algorithm>
#include <iostream>
#include <vector>
#include "visualizer.hpp"

// State structure to capture merge sort progress at each level
struct MergeSortState {
    int recursion_depth = 0;
    size_t elements_processed = 0;
    size_t comparisons_made = 0;
    std::string current_operation;
};

namespace sorting {

/**
 * @brief Recursively divides array into halves until base case is reached.
 * 
 * This function captures the divide phase state for visualization purposes.
 */
void mergeSortDivide(std::vector<int>& data, size_t left, size_t right, MergeSortState& state) {
    if (left >= right - 1) {
        // Base case: single element or empty range is already sorted
        return;
    }

    ++state.recursion_depth;
    
    // Calculate midpoint for division
    const auto mid = left + (right - left) / 2;
    
    // Recursively sort the left half
    mergeSortDivide(data, left, mid, state);
    
    // Capture divide point visualization data
    if constexpr (Config::VERBOSE >= 1) {
        std::cout << "[DIVIDE] Depth " << state.recursion_depth 
                  << ": Split range [" << left << ", " << right - 1 
                  << "] at mid = " << mid << "\n";
    }

    // Recursively sort the right half
    mergeSortDivide(data, mid, right, state);
}

/**
 * @brief Merges two sorted subarrays into a single sorted array.
 * 
 * This is the conquer phase where actual sorting occurs through comparison and placement.
 */
void mergeConquer(std::vector<int>& data, size_t left, size_t mid, size_t right, MergeSortState& state) {
    // Create temporary buffer for merged result
    std::vector<int> temp(right - left);
    
    const auto* left_ptr = &data[left];
    const auto* mid_ptr = &data[mid];
    const auto* right_ptr = &data[right];
    auto* temp_ptr = temp.data();

    // Perform the merge with detailed comparison logging
    while (left < mid && mid <= right) {
        ++state.comparisons_made;
        
        if (*left_ptr <= *mid_ptr) {
            *(temp_ptr++) = *(left_ptr++);
            if constexpr (Config::VERBOSE >= 2) {
                std::cout << "[MERGE] Depth " << state.recursion_depth 
                          << ": Placed " << *left_ptr - Config::OFFSET << " from left\n";
            }
        } else {
            *(temp_ptr++) = *(mid_ptr++);
            if constexpr (Config::VERBOSE >= 2) {
                std::cout << "[MERGE] Depth " << state.recursion_depth 
                          << ": Placed " << *mid_ptr - Config::OFFSET << " from right\n";
            }
        }
    }

    // Copy remaining elements from left subarray if any remain
    while (left < mid) {
        *(temp_ptr++) = *(left_ptr++);
        ++state.elements_processed;
    }

    // Copy remaining elements from right subarray if any remain
    while (mid <= right) {
        *(temp_ptr++) = *(mid_ptr++);
        ++state.elements_processed;
    }

    // Write merged result back to original array
    std::copy(temp.begin(), temp.end(), data.begin() + left);

    // Capture conquer completion state for visualization
    if constexpr (Config::VERBOSE >= 1) {
        std::cout << "[CONQUER] Depth " << state.recursion_depth 
                  << ": Merged range [" << left << ", " << right - 1 << "] completed\n";
    }

    // Reset depth after returning from this merge operation
    --state.recursion_depth;
}

/**
 * @brief Main entry point for merge sort algorithm.
 * 
 * Orchestrates the divide and conquer strategy with state capture at each phase.
 */
void mergeSort(std::vector<int>& data, MergeSortState& state) {
    if (data.empty()) return;

    // Initial call to start recursive division
    mergeSortDivide(data, 0, static_cast<size_t>(data.size()), state);

    // Capture final algorithm statistics
    state.elements_processed += data.size();
    
    if constexpr (Config::VERBOSE >= 2) {
        std::cout << "\n[SUMMARY] Total comparisons: " << state.comparisons_made 
                  << ", Max recursion depth: " << state.recursion_depth << "\n";
    }

    // Return to initial depth level
    --state.recursion_depth;
}

/**
 * @brief Performs merge sort on a copy of the input data.
 * 
 * This wrapper function is useful when you don't want to modify the original array.
 */
std::vector<int> mergeSortCopy(const std::vector<int>& input) {
    MergeSortState state;
    auto sorted_data = input;  // Make a copy
    
    mergeSort(sorted_data, state);
    
    return sorted_data;
}

/**
 * @brief Visualizes the current sort progress at each recursion level.
 */
void visualizeMergeSortProgress(const std::vector<int>& data, const MergeSortState& state) {
    if constexpr (Config::VERBOSE >= 1) {
        std::cout << "\n[VISUALIZATION] Current depth: " << state.recursion_depth 
                  << ", Elements processed: " << state.elements_processed;
        
        // Show first few elements for quick visual feedback
        const auto preview_size = Config::PREVIEW_SIZE < data.size() ? Config::PREVIEW_SIZE : static_cast<size_t>(data.size());
        std::cout << "\nPreview (first " << preview_size << "): ";
        for (size_t i = 0; i < preview_size && i < data.size(); ++i) {
            if constexpr (Config::COLOR_OUTPUT) {
                std::cout << ColorCode::GREEN << data[i] - Config::OFFSET 
                          << ResetColor << ", ";
            } else {
                std::cout << data[i] - Config::OFFSET << ", ";
            }
        }
        std::cout << "\n";
    }
}

/**
 * @brief Returns the theoretical minimum number of comparisons for merge sort.
 */
size_t getMergeSortLowerBound(size_t n) {
    return (n > 1) ? static_cast<size_t>(n * std::log2(static_cast<double>(n))) - n + 1 : 0;
}

/**
 * @brief Returns the actual number of comparisons made during sorting.
 */
size_t getActualComparisons(const MergeSortState& state) {
    return state.comparisons_made;
}

} // namespace sorting