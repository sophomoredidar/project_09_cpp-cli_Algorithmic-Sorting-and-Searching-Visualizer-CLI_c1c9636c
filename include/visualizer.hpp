#include <string>
#include <vector>
#include <cstdint>
#include <functional>

namespace visualizer {

// ============================================================================
// ANSI Color Codes for Terminal Output (256-color support)
// ============================================================================

enum class Color : uint8_t {
    // Basic colors
    BLACK = 0,   RED = 1,   GREEN = 2,   YELLOW = 3,
    BLUE = 4,    MAGENTA = 5, CYAN = 6, WHITE = 7,
    
    // Bright variants
    BRIGHT_BLACK = 8, BRIGHT_RED = 9, BRIGHT_GREEN = 10, BRIGHT_YELLOW = 11,
    BRIGHT_BLUE = 12, BRIGHT_MAGENTA = 13, BRIGHT_CYAN = 14, BRIGHT_WHITE = 15,
    
    // Special colors for visualization states
    SORTED_COLOR = 89,   // Greenish - sorted elements
    SWAP_COLOR = 208,    // Yellow/Orange - being swapped
    COMPARE_COLOR = 236, // Light blue - currently comparing
    INSERTION_COLOR = 174,// Pink - insertion sort active element
    PARTITION_COLOR = 95,   // Purple - quicksort partition boundary
    MERGE_COLOR = 80,      // Teal - merge operation active
    SEARCH_KEY_COLOR = 230,// White - search key in binary/linear search
};

// ANSI escape sequence generator
std::string ansi_escape(Color color);
std::string ansi_reset();
std::string ansi_bold();
std::string ansi_dim();
std::string ansi_italic(bool italic = true);
std::string ansi_underline(bool underline = true);
std::string ansi_hidden(bool hidden = true);

// ============================================================================
// Visualization State Enumerations
// ============================================================================

enum class SortAlgorithm {
    BUBBLE_SORT,
    QUICKSORT,
    MERGESORT,
    INSERTION_SORT,
    SELECTION_SORT,
    HEAPSORT,
    RADIX_SORT,
    COUNTING_SORT,
    COCKTAIL_SHAKER,
    GONNET,
    SHELL_SORT,
    BUCKET_SORT,
    TIMSORT,
    UNKNOWN
};

enum class SearchAlgorithm {
    LINEAR_SEARCH,
    BINARY_SEARCH,
    INTERPOLATION_SEARCH,
    JUMP_SEARCH,
    FIBONACCI_SEARCH,
    TERNARY_SEARCH,
    UNKNOWN
};

// ============================================================================
// Visualization Configuration Structure
// ============================================================================

struct Config {
    uint32_t default_array_size = 100;
    double animation_delay_ms = 50.0;
    bool enable_colors = true;
    SortAlgorithm default_sort_algorithm = SortAlgorithm::QUICKSORT;
    SearchAlgorithm default_search_algorithm = SearchAlgorithm::LINEAR_SEARCH;
    uint32_t max_display_width = 80;
    bool show_step_numbers = false;
    uint32_t step_number_prefix_length = 4;
};

// ============================================================================
// Array Display Formatters
// ============================================================================

std::string format_array(const std::vector<int>& data, 
                         const Config& config = Config{},
                         Color highlight_color = Color::BRIGHT_WHITE);

std::string format_array_with_states(const std::vector<std::pair<int, int>>& data, // value, state_code
                                     uint8_t sorted_state = 0x10,
                                     uint8_t swap_state = 0x20,
                                     uint8_t compare_state = 0x40,
                                     const Config& config = Config{},
                                     Color highlight_color = Color::BRIGHT_WHITE);

std::string format_array_with_states(const std::vector<int>& data, 
                                     const std::vector<Color>& colors,
                                     const Config& config = Config{});

// ============================================================================
// Step Visualization Functions
// ============================================================================

struct SortStep {
    uint32_t step_number;
    std::string description;
    std::vector<std::pair<int, int>> array_states; // value, state_code
    
    SortStep(uint32_t num = 0, const std::string& desc = "", 
             const std::vector<std::pair<int,int>>& states = {})
        : step_number(num), description(desc), array_states(states) {}
};

std::string render_sort_step(const SortStep& step, const Config& config);

struct SearchStep {
    uint32_t step_number;
    int search_key;
    std::vector<std::pair<int, int>> array_states; // value, state_code
    
    SearchStep(uint32_t num = 0, int key = -1, 
               const std::vector<std::pair<int,int>>& states = {})
        : step_number(num), search_key(key), array_states(states) {}
};

std::string render_search_step(const SearchStep& step, const Config& config);

// ============================================================================
// Progress and Status Indicators
// ============================================================================

std::string format_progress_bar(uint32_t current, uint32_t total, 
                                double completion_percentage = 0.0f);

std::string format_status_message(std::string message, Color status_color = Color::BRIGHT_WHITE);

std::string format_algorithm_info(SortAlgorithm algorithm, const std::vector<int>& initial_data);
std::string format_search_result(SearchAlgorithm algorithm, int key, bool found, uint32_t steps_taken);

// ============================================================================
// Comparison Logging Functions
// ============================================================================

struct ComparisonLog {
    uint32_t comparison_number;
    int index_a;
    int index_b;
    int value_a;
    int value_b;
    std::string result; // "a < b", "a == b", "a > b"
    
    ComparisonLog(uint32_t num = 0, int idx_a = -1, int idx_b = -1, 
                  int val_a = 0, int val_b = 0, const std::string& res = "")
        : comparison_number(num), index_a(idx_a), index_b(idx_b),
          value_a(val_a), value_b(val_b), result(res) {}
};

std::string render_comparison_log(const ComparisonLog& log);
std::vector<ComparisonLog> parse_comparison_string(const std::string& str);

// ============================================================================
// Utility Functions for Visualization
// ============================================================================

uint32_t clamp_to_display_width(uint32_t width, uint32_t max_width = 80);

bool is_terminal_color_supported();

void set_visualization_config(Config config);

Config get_current_config() const;

std::string generate_random_array_description(int min_value, int max_value, 
                                              size_t array_size);

// ============================================================================
// Type Definitions for State Codes (bit flags)
// ============================================================================

using ArrayState = uint8_t;

constexpr ArrayState STATE_NORMAL = 0x00;
constexpr ArrayState STATE_SORTED = 0x10;
constexpr ArrayState STATE_SWAPPING = 0x20;
constexpr ArrayState STATE_COMPARING = 0x40;
constexpr ArrayState STATE_SEARCH_KEY = 0x80;

// ============================================================================
// Exception Types for Visualization Errors
// ============================================================================

class VisualizerException : public std::exception {
public:
    explicit VisualizerException(const std::string& message) 
        : msg_(std::move(message)) {}
    
    const char* what() const noexcept override { return msg_.c_str(); }
private:
    std::string msg_;
};

// ============================================================================
// Forward Declarations for Implementation Files
// ============================================================================

namespace sorting {
    void bubble_sort_visualize(std::vector<int>& data, uint32_t delay_ms = 50);
    void quicksort_visualize(std::vector<int>& data, int low, int high, 
                            const Config& config = {});
    void mergesort_visualize(std::vector<int>& data, size_t left, size_t right,
                           const Config& config = {});
}

namespace searching {
    uint32_t linear_search_with_steps(const std::vector<int>& data, int key, 
                                     const Config& config = {});
    uint32_t binary_search_with_steps(const std::vector<int>& data, int low, int high, int key,
                                    const Config& config = {});
}

// ============================================================================
// Global Configuration (thread-local recommended in production)
// ============================================================================

extern thread_local Config g_config;

inline void set_visualization_config(Config config) {
    if (!config.enable_colors && !is_terminal_color_supported()) {
        // Fallback to monochrome mode
    } else {
        g_config = std::move(config);
    }
}

// ============================================================================
// Inline Utility Functions
// ============================================================================

inline uint32_t clamp_to_display_width(uint32_t width, uint32_t max_width) {
    return (width > max_width) ? max_width : width;
}

inline bool is_terminal_color_supported() {
#ifdef __linux__
    // Check for terminal capabilities
#endif
    return true; // Assume support unless explicitly disabled
}

// ============================================================================
// Color Code Helper Functions
// ============================================================================

namespace colors {
    
constexpr uint8_t get_ansi_code(Color c) {
    switch (c) {
        case Color::BLACK:     return 30;
        case Color::RED:       return 31;
        case Color::GREEN:     return 32;
        case Color::YELLOW:    return 33;
        case Color::BLUE:      return 34;
        case Color::MAGENTA:   return 35;
        case Color::CYAN:      return 36;
        case Color::WHITE:     return 37;
        
        case Color::BRIGHT_BLACK:    return 90;
        case Color::BRIGHT_RED:      return 91;
        case Color::BRIGHT_GREEN:    return 92;
        case Color::BRIGHT_YELLOW:   return 93;
        case Color::BRIGHT_BLUE:     return 94;
        case Color::BRIGHT_MAGENTA:  return 95;
        case Color::BRIGHT_CYAN:     return 96;
        case Color::BRIGHT_WHITE:    return 97;
        
        // Special visualization colors (256-color palette)
        default: {
            int index = static_cast<int>(c);
            if (index >= 0 && index < 256) {
                return index + 16; // Shift to bright/truecolor range
            }
            break;
        }
    }
    return -1; // Invalid color code
}

inline std::string format_color_code(Color c, bool bold = false) {
    if (!c.enable_colors) return "";
    
    int ansi_code = get_ansi_code(c);
    if (ansi_code < 0) return "\x1b[0m"; // Reset
    
    std::string result;
    if (bold) {
        result += "\x1b[1m";
    }
    result += "\x1b[" + std::to_string(ansi_code) + "m";
    
    return result.empty() ? "" : result;
}

inline Color get_sorted_color() {
    // Returns a nice green for sorted elements
    return Color(89); 
}

inline Color get_swap_color() {
    // Returns yellow/orange for swapping operations
    return Color(208);
}

inline Color get_compare_color() {
    // Returns light blue for comparisons
    return Color(236);
}

// ============================================================================
// End of Header File
// ============================================================================

} // namespace visualizer

#endif // VISUALIZER_HPP