#include "searching.hpp"
#include "../output/console_renderer.hpp"
#include <iostream>
#include <vector>
#include <algorithm>

// Binary search implementation with detailed comparison logging for educational visualization
namespace searching {

    /**
     * Performs binary search on a sorted array.
     * Logs each comparison step to the console for visualization purposes.
     * 
     * @param arr The sorted input array (must be sorted in ascending order)
     * @param target The value to search for
     * @return Index of target if found, -1 otherwise
     */
    int binary_search(const std::vector<int>& arr, int target, bool verbose = true) {
        // Use a copy to avoid modifying the original array (important for visualization state)
        std::vector<int> current_state = arr;
        
        int left = 0;
        int right = static_cast<int>(arr.size()) - 1;
        int iterations = 0;

        while (left <= right) {
            // Calculate middle index safely to avoid overflow
            int mid = left + (right - left) / 2;
            
            if (verbose) {
                std::string status;
                
                if (current_state[mid] == target) {
                    status = "FOUND";
                } else if (target < current_state[mid]) {
                    status = "< mid";
                } else {
                    status = "> mid";
                }

                // Log the comparison step with ANSI colors for visualization
                render::print_step(
                    iterations, 
                    left, 
                    right, 
                    mid, 
                    target,
                    current_state[mid],
                    status.c_str()
                );
            }

            if (current_state[mid] == target) {
                return mid;
            } else if (target < current_state[mid]) {
                // Target is in the left half
                right = mid - 1;
            } else {
                // Target is in the right half
                left = mid + 1;
            }

            iterations++;
        }

        return -1;
    }

    /**
     * Performs binary search with enhanced logging that includes array state snapshots.
     * Useful for detailed educational demonstrations showing how the search space shrinks.
     */
    int binary_search_detailed(const std::vector<int>& arr, int target) {
        // Capture initial state before any modifications
        render::print_header("Binary Search - Detailed Mode");
        
        return binary_search(arr, target);
    }

    /**
     * Returns metadata about the search process for potential external visualization.
     */
    std::pair<int, int> get_binary_search_stats(const std::vector<int>& arr, int target) {
        // For detailed statistics (e.g., number of comparisons), 
        // we would need to track these internally or return them via a callback.
        // This is a placeholder for future extensibility.
        return {-1, -1};  // Not implemented in this basic version
    }

}  // namespace searching