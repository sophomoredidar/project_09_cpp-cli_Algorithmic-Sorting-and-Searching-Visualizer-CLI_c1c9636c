#include <iostream>
#include <vector>
#include <string>
#include "config.hpp"  // For animation delays and other configuration
// Include visualizer interface if available (adjust path as needed)
#include "../include/visualizer.hpp" 

namespace algorithm {
    namespace searching {
        /**
         * Performs a linear search through an array to find a target value.
         * 
         * Linear search is the simplest searching algorithm with O(n) time complexity.
         * It checks each element sequentially until finding the target or reaching the end.
         * 
         * @param arr The input vector containing elements to search
         * @param target The value to search for
         * @return Index of target if found, -1 otherwise
         */
        int linear_search(const std::vector<int>& arr, int target) {
            // Visualization: Display initial state before searching begins
            visualize_step("Starting Linear Search", 
                          "Searching for target:", std::to_string(target),
                          "Array size:", std::to_string(arr.size()),
                          true);  // Show animation

            int index = -1;
            
            // Iterate through each element with step-by-step visualization
            for (size_t i = 0; i < arr.size(); ++i) {
                visualize_step("Comparing", 
                              "Index:", std::to_string(i),
                              "Value at [", std::to_string(arr[i]), "]");

                if (arr[i] == target) {
                    index = static_cast<int>(i);
                    
                    // Visualization: Highlight successful match with color code
                    visualize_step("FOUND!", 
                                  "Target found at index:", std::to_string(index),
                                  "Value:", std::to_string(arr[index]),
                                  true, 16);  // Green highlight

                    break;
                } else {
                    // Visualization: Show mismatch without highlighting target color
                    visualize_step("Mismatch", 
                                  "Current value:", std::to_string(arr[i]),
                                  "Target:", std::to_string(target),
                                  false, 0);
                }
            }

            if (index == -1) {
                // Visualization: Display not found message with red color code
                visualize_step("NOT FOUND", 
                              "Target value does not exist in array.",
                              "Searched:", std::to_string(arr.size()), "elements.",
                              true, 9);  // Red highlight for error state
            } else {
                // Visualization: Show final result with success color code
                visualize_step("RESULT", 
                              "Search completed successfully!",
                              "Target value found at index:", std::to_string(index),
                              true, 10);  // Green highlight for success
            }

            return index;
        }

        /**
         * Performs a linear search with detailed comparison logging.
         * This version provides more verbose output suitable for educational purposes.
         */
        int linear_search_verbose(const std::vector<int>& arr, 
                                 int target,
                                 bool show_colors = true) {
            if (arr.empty()) {
                return -1;  // Cannot search empty array
            }

            // Header visualization with color code for section title
            visualize_step("LINEAR SEARCH VERBOSE MODE", 
                          "Detailed comparison-by-comparison output enabled.",
                          "", show_colors, 6);  // Blue highlight

            int comparisons = 0;
            bool found = false;
            
            std::string separator = "";
            if (show_colors) {
                separator = "\n";
            } else {
                separator = " ";
            }

            for (size_t i = 0; i < arr.size(); ++i) {
                comparisons++;
                
                // Format comparison message with appropriate color code
                std::string status_color = show_colors ? 
                    (arr[i] == target ? 16 : 9) : 0;

                visualize_step("COMPARISON", 
                              separator + "Index [" + std::to_string(i) + "] | Value: " + 
                              std::to_string(arr[i]) + " vs Target: " + 
                              std::to_string(target),
                              "", show_colors, status_color);

                if (arr[i] == target) {
                    found = true;
                    
                    // Final result visualization with success color code
                    visualize_step("SUCCESS", 
                                  separator + "MATCH FOUND!",
                                  "Target value: " + std::to_string(target) + 
                                  " located at index [" + std::to_string(i) + "] after " + 
                                  std::to_string(comparisons) + " comparisons.",
                                  true, 10);

                    return static_cast<int>(i);
                }
            }

            // Not found result visualization with error color code
            visualize_step("NOT FOUND", 
                          separator + "Target value: " + std::to_string(target) + 
                          " not present in array.",
                          "Total comparisons made: " + std::to_string(comparisons),
                          true, 9);

            return -1;
        }

    } // namespace searching
} // namespace algorithm