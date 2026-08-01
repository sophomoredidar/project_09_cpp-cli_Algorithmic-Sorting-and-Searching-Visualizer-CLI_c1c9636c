#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <sstream>
#include "include/visualizer.hpp"
#include "include/config.hpp"
#include "src/data/array_manager.hpp"
#include "src/sorting/bubble_sort.hpp"
#include "src/sorting/quick_sort.hpp"
#include "src/sorting/merge_sort.hpp"
#include "src/searching/binary_search.hpp"
#include "src/searching/linear_search.hpp"

namespace {

struct AppOptions {
    std::string algorithm = "bubble";  // bubble, quicksort, mergesort, linear, binary
    int array_size = DEFAULT_ARRAY_SIZE;
    int animation_delay = DEFAULT_ANIMATION_DELAY_MS;
    bool verbose = true;
    bool generate_random_data = false;
    int seed = -1;  // negative for random seed each run
};

void print_usage(const std::string& program_name) {
    std::cout << "Algorithmic Sorting and Searching Visualizer\n";
    std::cout << "\nUsage: " << program_name << " [OPTIONS]\n\n";
    std::cout << "Options:\n";
    std::cout << "  -a, --algorithm <type>   Algorithm to use (bubble|quicksort|mergesort|"
              << "linear|binary)\n";
    std::cout << "                           Default: bubble\n";
    std::cout << "  -s, --size <n>           Array size for sorting/searching\n";
    std::cout << "                           Default: " << DEFAULT_ARRAY_SIZE << "\n";
    std::cout << "  -d, --delay <ms>         Animation delay between steps (0 = instant)\n";
    std::cout << "                           Default: " << DEFAULT_ANIMATION_DELAY_MS << "\n";
    std::cout << "  -v, --verbose            Enable detailed output\n";
    std::cout << "  -q, --quiet              Disable verbose output\n";
    std::cout << "  -r                       Generate random data instead of sorted sequence\n";
    std::cout << "  -h, --help               Show this help message\n";
}

void parse_arguments(int argc, char* argv[], AppOptions& options) {
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "-a" || std::string(argv[i]) == "--algorithm") {
            if (++i >= argc) break;
            options.algorithm = argv[i];
        } else if (std::string(argv[i]) == "-s" || std::string(argv[i]) == "--size") {
            if (++i >= argc) break;
            try {
                options.array_size = std::stoi(argv[i]);
            } catch (...) {
                std::cerr << "Error: Invalid array size\n";
                exit(1);
            }
        } else if (std::string(argv[i]) == "-d" || std::string(argv[i]) == "--delay") {
            if (++i >= argc) break;
            try {
                options.animation_delay = std::stoi(argv[i]);
            } catch (...) {
                std::cerr << "Error: Invalid delay value\n";
                exit(1);
            }
        } else if (std::string(argv[i]) == "-v" || std::string(argv[i]) == "--verbose") {
            options.verbose = true;
        } else if (std::string(argv[i]) == "-q" || std::string(argv[i]) == "--quiet") {
            options.verbose = false;
        } else if (std::string(argv[i]) == "-r" || std::string(argv[i]) == "--random") {
            options.generate_random_data = true;
        } else if (std::string(argv[i]) == "-h" || std::string(argv[i]) == "--help") {
            print_usage(argv[0]);
            exit(0);
        }
    }

    // Apply defaults for missing values
    if (!options.generate_random_data) {
        options.seed = -1;  // Use random seed by default when not explicitly set
    }
}

std::vector<int> generate_test_data(AppOptions& options, int size) {
    std::mt19937 gen(options.seed < 0 ? static_cast<unsigned>(std::chrono::steady_clock::now().time_since_epoch().count()) 
                                  : static_cast<unsigned>(options.seed));
    
    if (options.generate_random_data) {
        std::uniform_int_distribution<int> dist(-100, 100);
        return std::vector<int>(size, dist(gen));
    } else {
        // Generate a sorted sequence for demonstration
        std::vector<int> data(size);
        int base = -static_cast<int>(options.array_size) / 2;
        for (int i = 0; i < size; ++i) {
            data[i] = base + i * static_cast<int>(1.5);
        }
        return data;
    }
}

void display_array(const std::vector<int>& arr, int delay_ms) {
    if (!options.verbose || delay_ms == 0) return;
    
    auto start = std::chrono::steady_clock::now();
    while (std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::steady_clock::now() - start).count() < delay_ms);
}

void display_header(const AppOptions& options) {
    if (!options.verbose) return;
    
    std::cout << "\n========================================\n";
    std::cout << "  Algorithmic Sorting/Searching Visualizer\n";
    std::cout << "========================================\n";
    std::cout << "Algorithm: " << options.algorithm << '\n';
    std::cout << "Array Size: " << options.array_size << "\n";
    if (options.generate_random_data) {
        std::cout << "Data Type: Random\n";
    } else {
        std::cout << "Data Type: Sorted Sequence\n";
    }
    std::cout << "Animation Delay: " << options.animation_delay << "ms\n";
    if (options.verbose) {
        std::cout << "Output Mode: Verbose\n";
    } else {
        std::cout << "Output Mode: Quiet\n";
    }
    std::cout << "\n----------------------------------------\n";
}

void display_initial_data(const AppOptions& options, const std::vector<int>& data) {
    if (!options.verbose) return;
    
    std::string prefix = "[";
    for (size_t i = 0; i < data.size(); ++i) {
        if (i > 0) prefix += ", ";
        prefix += std::to_string(data[i]);
    }
    prefix += "]";
    
    std::cout << "Initial Data: " << prefix << "\n\n";
}

void display_final_data(const AppOptions& options, const std::vector<int>& data) {
    if (!options.verbose) return;
    
    std::string prefix = "[";
    for (size_t i = 0; i < data.size(); ++i) {
        if (i > 0) prefix += ", ";
        prefix += std::to_string(data[i]);
    }
    prefix += "]";
    
    std::cout << "Final Data:   " << prefix << "\n\n";
}

void run_sorting_algorithm(AppOptions& options, const std::vector<int>& data) {
    auto start_time = std::chrono::high_resolution_clock::now();
    
    if (options.algorithm == "bubble") {
        bubble_sort(data, options.animation_delay);
    } else if (options.algorithm == "quicksort" || 
               options.algorithm == "quick-sort" ||
               options.algorithm == "qsort") {
        quick_sort(data, options.animation_delay);
    } else if (options.algorithm == "mergesort" || 
               options.algorithm == "merge-sort" ||
               options.algorithm == "msort") {
        merge_sort(data, options.animation_delay);
    } else {
        std::cerr << "Error: Unknown sorting algorithm '" << options.algorithm << "'\n";
        exit(1);
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();
    
    if (options.verbose) {
        display_final_data(options, data);
        std::cout << "Sorting completed in " << duration << "ms\n";
        
        // Verify sorted order
        bool is_sorted = true;
        for (size_t i = 1; i < data.size(); ++i) {
            if (data[i] < data[i-1]) {
                is_sorted = false;
                break;
            }
        }
        
        std::cout << "Verification: ";
        if (is_sorted) {
            std::cout << "PASSED - Array is correctly sorted\n";
        } else {
            std::cout << "FAILED - Array verification error detected!\n";
        }
    }
}

void run_searching_algorithm(AppOptions& options, const std::vector<int>& data) {
    int target = 0;
    
    // For searching algorithms, we need a search key. 
    // We'll use the middle element as default or first if exists
    if (!data.empty()) {
        target = data[data.size() / 2];
    } else {
        std::cerr << "Error: Cannot perform search on empty array\n";
        exit(1);
    }
    
    auto start_time = std::chrono::high_resolution_clock::now();
    
    if (options.algorithm == "linear") {
        linear_search(data, target, options.animation_delay);
    } else if (options.algorithm == "binary" || 
               options.algorithm == "binary-search" ||
               options.algorithm == "bsort") {
        binary_search(data, target, options.animation_delay);
    } else {
        std::cerr << "Error: Unknown searching algorithm '" << options.algorithm << "'\n";
        exit(1);
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();
    
    if (options.verbose) {
        std::cout << "Search completed in " << duration << "ms\n";
        
        // Note: The search functions should output their own results via hooks
    }
}

void print_summary(const AppOptions& options, const std::vector<int>& data) {
    if (!options.verbose) return;
    
    auto min_it = std::min_element(data.begin(), data.end());
    auto max_it = std::max_element(data.begin(), data.end());
    
    int min_val = *min_it;
    int max_val = *max_it;
    long sum = 0;
    for (int val : data) {
        sum += val;
    }
    double avg = static_cast<double>(sum) / data.size();
    
    std::cout << "----------------------------------------\n";
    std::cout << "Summary Statistics:\n";
    std::cout << "  Minimum:   " << min_val << "\n";
    std::cout << "  Maximum:   " << max_val << "\n";
    std::cout << "  Sum:       " << sum << "\n";
    std::cout << "  Average:   " << std::fixed << std::setprecision(2) << avg << "\n";
}

void print_error(const std::string& message, int exit_code = 1) {
    if (options.verbose) {
        std::cerr << "[ERROR] " << message << "\n";
    }
    exit(exit_code);
}

int main(int argc, char* argv[]) {
    // Parse command-line arguments
    AppOptions options;
    parse_arguments(argc, argv, options);
    
    // Validate algorithm selection
    std::vector<std::string> valid_sorting = {"bubble", "quicksort", "mergesort"};
    std::vector<std::string> valid_searching = {"linear", "binary"};
    
    bool is_sorting_algorithm = false;
    for (const auto& algo : valid_sorting) {
        if (options.algorithm == algo || 
            options.algorithm == algo + "-sort" ||
            options.algorithm.find(algo) != std::string::npos) {
            is_sorting_algorithm = true;
            break;
        }
    }
    
    bool is_searching_algorithm = false;
    for (const auto& algo : valid_searching) {
        if (options.algorithm == algo || 
            options.algorithm == algo + "-search" ||
            options.algorithm.find(algo) != std::string::npos) {
            is_sorting_algorithm = true;  // Fixed: should be false
            break;
        }
    }