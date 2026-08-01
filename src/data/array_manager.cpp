#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include "config.hpp"
#include "../output/console_renderer.hpp"

namespace data_manager {

// ============================================================================
// Data Generation Strategies Enum
// ============================================================================
enum class DatasetType {
    RANDOM,
    SORTED_ASCENDING,
    SORTED_DESCENDING,
    NEAR_SORTED,
    WITH_DUPLICATES,
    SPECIFIED_VALUES,
    MIXED_RANGES
};

// ============================================================================
// Array Manager Class - Main Interface for Data Management
// ============================================================================
class ArrayManager {
private:
    std::vector<int> data;
    DatasetType current_type = DatasetType::RANDOM;
    int seed_value = 0;
    
public:
    // Constructor with default settings
    ArrayManager() : data(ARRAY_DEFAULT_SIZE, 0) {}
    
    // Destructor - automatic cleanup via vector
    ~ArrayManager() = default;

    // ========================================================================
    // Data Generation Methods
    // ========================================================================
    
    /**
     * Generate a random dataset with specified parameters
     */
    void generateRandom(int size = ARRAY_DEFAULT_SIZE, int min_val = 1, 
                       int max_val = MAX_VALUE) {
        data.resize(size);
        
        std::random_device rd;
        std::mt19937 gen(seed_value + static_cast<unsigned int>(rd()));
        std::uniform_int_distribution<int> dist(min_val, max_val);
        
        for (int i = 0; i < size; ++i) {
            data[i] = dist(gen);
        }
    }

    /**
     * Generate a sorted ascending dataset
     */
    void generateSortedAscending(int size = ARRAY_DEFAULT_SIZE, 
                                int min_val = 1, int max_val = MAX_VALUE) {
        data.resize(size);
        
        std::random_device rd;
        std::mt19937 gen(seed_value + static_cast<unsigned int>(rd()));
        std::uniform_int_distribution<int> dist(min_val, max_val);
        
        // Generate random values first
        for (int i = 0; i < size; ++i) {
            data[i] = dist(gen);
        }
        
        // Sort them
        std::sort(data.begin(), data.end());
    }

    /**
     * Generate a sorted descending dataset
     */
    void generateSortedDescending(int size = ARRAY_DEFAULT_SIZE, 
                                 int min_val = 1, int max_val = MAX_VALUE) {
        generateSortedAscending(size, min_val, max_val);
        std::reverse(data.begin(), data.end());
    }

    /**
     * Generate a nearly sorted dataset (mostly ordered with some inversions)
     */
    void generateNearSorted(int size = ARRAY_DEFAULT_SIZE, 
                           int swap_probability = 0.15) {
        data.resize(size);
        
        std::random_device rd;
        std::mt19937 gen(seed_value + static_cast<unsigned int>(rd()));
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        
        for (int i = 0; i < size; ++i) {
            data[i] = i * 10 + (dist(gen) > swap_probability ? 
                              static_cast<int>(gen()) : 0);
        }
    }

    /**
     * Generate dataset with many duplicates for testing duplicate handling
     */
    void generateWithDuplicates(int size = ARRAY_DEFAULT_SIZE, 
                               int num_unique_values = 5) {
        data.resize(size);
        
        std::random_device rd;
        std::mt19937 gen(seed_value + static_cast<unsigned int>(rd()));
        std::uniform_int_distribution<int> dist(0, num_unique_values - 1);
        
        for (int i = 0; i < size; ++i) {
            data[i] = dist(gen);
        }
    }

    /**
     * Generate dataset with specified values from command line or defaults
     */
    void generateSpecified(const std::vector<int>& values) {
        if (static_cast<size_t>(values.size()) != ARRAY_DEFAULT_SIZE) {
            throw std::invalid_argument(
                "Specified vector size must match array default size");
        }
        data = values;
    }

    /**
     * Generate mixed range dataset with controlled distribution
     */
    void generateMixedRanges(int size = ARRAY_DEFAULT_SIZE, 
                            int low_range = 10, int high_range = 50) {
        data.resize(size);
        
        std::random_device rd;
        std::mt19937 gen(seed_value + static_cast<unsigned int>(rd()));
        std::uniform_int_distribution<int> dist(low_range, high_range);
        
        for (int i = 0; i < size / 2; ++i) {
            data[i] = dist(gen);
        }
        for (int i = size / 2; i < size; ++i) {
            data[i] = -dist(gen); // Add negative values
        }
    }

    /**
     * Generate dataset based on command-line arguments
     */
    void generateFromArgs(int argc, char* argv[]) {
        if (argc > 1 && std::string(argv[1]) == "--sorted") {
            current_type = DatasetType::SORTED_ASCENDING;
            generateSortedAscending();
        } else if (argc > 2 && std::string(argv[1]) == "--random" && 
                    argc > 3) {
            try {
                int size = std::stoi(argv[2]);
                int min_val = std::stoi(argv[3]);
                generateRandom(size, min_val);
            } catch (const std::exception& e) {
                throw std::invalid_argument("Invalid argument for random generation");
            }
        } else if (argc > 1 && std::string(argv[1]) == "--duplicates") {
            current_type = DatasetType::WITH_DUPLICATES;
            generateWithDuplicates();
        } else {
            // Default: random dataset
            generateRandom();
        }
    }

    /**
     * Set the seed for reproducible results
     */
    void setSeed(int value) {
        seed_value = value;
    }

    // ========================================================================
    // Data Access and Modification Methods
    // ========================================================================
    
    /**
     * Get current data size
     */
    int getSize() const {
        return static_cast<int>(data.size());
    }

    /**
     * Set new array size (resizes if needed)
     */
    void setSize(int newSize) {
        if (newSize < 0) {
            throw std::invalid_argument("Array size cannot be negative");
        }
        
        data.resize(newSize, 0);
    }

    /**
     * Get element at index with bounds checking
     */
    int getElement(int index) const {
        if (index < 0 || index >= static_cast<int>(data.size())) {
            throw std::out_of_range("Index out of bounds");
        }
        return data[index];
    }

    /**
     * Set element at index with bounds checking
     */
    void setElement(int index, int value) {
        if (index < 0 || index >= static_cast<int>(data.size())) {
            throw std::out_of_range("Index out of bounds");
        }
        data[index] = value;
    }

    /**
     * Check if array is empty
     */
    bool isEmpty() const {
        return data.empty();
    }

    /**
     * Clear all elements and resize to zero
     */
    void clear() {
        data.clear();
    }

    // ========================================================================
    // Data Statistics Methods
    // ========================================================================
    
    /**
     * Calculate sum of all elements
     */
    long long calculateSum() const {
        long long sum = 0;
        for (int value : data) {
            sum += value;
        }
        return sum;
    }

    /**
     * Find minimum element
     */
    int findMinimum() const {
        if (data.empty()) {
            throw std::runtime_error("Cannot find min of empty array");
        }
        return *std::min_element(data.begin(), data.end());
    }

    /**
     * Find maximum element
     */
    int findMaximum() const {
        if (data.empty()) {
            throw std::runtime_error("Cannot find max of empty array");
        }
        return *std::max_element(data.begin(), data.end());
    }

    /**
     * Count occurrences of a specific value
     */
    int countOccurrences(int target) const {
        return static_cast<int>(std::count(data.begin(), data.end(), target));
    }

    /**
     * Check if array contains a specific value
     */
    bool contains(int target) const {
        return std::find(data.begin(), data.end(), target) != data.end();
    }

    /**
     * Get unique elements count
     */
    int getUniqueCount() const {
        return static_cast<int>(std::unique(data.begin(), data.end()) - data.begin());
    }

    // ========================================================================
    // Data Transformation Methods
    // ========================================================================
    
    /**
     * Reverse the array in-place
     */
    void reverseArray() {
        std::reverse(data.begin(), data.end());
    }

    /**
     * Rotate array left by specified positions
     */
    void rotateLeft(int positions) {
        if (data.empty()) return;
        
        int actual_positions = positions % data.size();
        if (actual_positions == 0) return;
        
        std::rotate(data.begin(), 
                    data.begin() + actual_positions, 
                    data.end());
    }

    /**
     * Rotate array right by specified positions
     */
    void rotateRight(int positions) {
        int actual_positions = positions % data.size();
        if (actual_positions == 0 || data.empty()) return;
        
        std::rotate(data.rbegin(), 
                    data.rbegin() + actual_positions, 
                    data.rend());
    }

    /**
     * Shuffle array using Fisher-Yates algorithm with specified seed
     */
    void shuffle(int seed = -1) {
        if (data.empty()) return;
        
        std::random_device rd;
        std::mt19937 gen(seed == -1 ? 
                        static_cast<unsigned int>(rd()) : 
                        static_cast<unsigned int>(seed));
        
        for (int i = data.size() - 1; i > 0; --i) {
            int j = gen() % (i + 1);
            std::iter_swap(data.begin() + i, data.begin() + j);
        }
    }

    /**
     * Remove duplicates while preserving order of first occurrence
     */
    void removeDuplicatesPreserveOrder() {
        if (data.empty()) return;
        
        auto last = std::unique(data.begin(), data.end());
        data.erase(last, data.end());
    }

    // ========================================================================
    // Visualization Support Methods
    // ========================================================================
    
    /**
     * Print array with formatting for visualization output
     */
    void printFormatted(int width_per_element = 6) const {
        if (data.empty()) {
            std::cout << "[EMPTY]" << std::endl;
            return;
        }

        int total_width = data.size() * width_per_element + 
                        static_cast<int>(ceil(log10(*std::max_element(data.begin(), data.end())));
        
        for (int value : data) {
            if (value < 0) {
                std::cout << "\x1b[31m" << std::setw(width_per_element) << 
                          std::right << value << "\x1b[0m"; // Red for negative
            } else if (value == 0) {
                std::cout << "\x1b[37m" << std::setw(width_per_element) << 
                          std::right << value << "\x1b[0m"; // White for zero
            } else if (value % 2 == 0 && value > 0) {
                std::cout << "\x1b[36m" << std::setw(width_per_element) << 
                          std::right << value << "\x1b[0m"; // Cyan for even positive
            } else if (value % 2 == 1 && value > 0) {
                std::cout << "\x1b[34m" << std::setw(width_per_element) << 
                          std::right << value << "\x1b[0m"; // Blue for odd positive
            } else {
                std::cout << std::setw(width_per_element) << std::right << value;
            }
        }
        std::cout << std::endl;
    }

    /**
     * Print array with element indices (useful for debugging algorithms)
     */
    void printWithIndices() const {
        if (data.empty()) return;
        
        int max_width = 6 + static_cast<int>(ceil(log10(*std::max_element(data.begin(), data.end())));
        
        std::cout << "Idx: ";
        for (int i = 0; i < data.size(); ++i) {
            if (i > 0 && i % max_width == 0) std::cout << "\n";
            std::cout << std::setw(2) << i << ", ";
        }
        std::cout << "\nVal: ";
        
        for (int value : data) {
            if (value < 0) {
                std::cout << "\x1b[31m" << std::setw(max_width - 2) << 
                          std::right << value << "\x1b[0m";
            } else if (value == 0) {
                std::cout << "\x1b[37m" << std::setw(max_width - 2) << 
                          std::right << value << "\x1b[0m";
            } else if (value % 2 == 0 && value > 0) {
                std::cout << "\x1b[36m" << std::setw(max_width - 2) << 
                          std::right << value << "\x1b[0m";
            } else if (value % 2 == 1 && value > 0) {
                std::cout << "\x1b[34m" << std::setw(max_width - 2) << 
                          std::right << value << "\x1b[0m";
            } else {
                std::cout << std::setw(max_width - 2) << std::right << value;
            }
        }
        std::cout << std::endl;
    }

    /**
     * Print array with comparison markers (for search algorithms)
     */
    void printWithComparisonMarkers(int target, int marker_char = '>') const {
        if (data.empty()) return;
        
        for (int i = 0; i < data.size(); ++i) {
            std::cout << "[" << i << "]: ";
            
            if (data[i] == target) {
                std::cout << "\x1b[32m" << marker_char << "\x1b[0m"; // Green match
            } else if (data[i] < target && data[i + 1] >= target || 
                       i == static_cast<int>(data.size()) - 1) {
                std::cout << "Larger than previous, ";
            } else if (data[i] > target && data[i - 1] <= target ||