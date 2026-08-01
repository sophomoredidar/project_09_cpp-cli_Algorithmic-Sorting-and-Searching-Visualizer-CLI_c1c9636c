#include <cstdint>

namespace config {

// =============================================================================
// ARRAY SIZES AND DATA LIMITS
// =============================================================================

/// Small default size for interactive demonstrations and testing
constexpr std::size_t DEFAULT_ARRAY_SIZE = 20;

/// Medium size for more substantial visualizations without excessive output
constexpr std::size_t MEDIUM_ARRAY_SIZE = 50;

/// Large size for performance testing (may produce verbose output)
constexpr std::size_t LARGE_ARRAY_SIZE = 100;

/// Maximum allowed array size to prevent memory issues or excessive output
constexpr std::size_t MAX_ARRAY_SIZE = 5000;

// =============================================================================
// ANIMATION DELAYS AND TIMING
// =============================================================================

/// Delay in milliseconds between each sorting/searching step (normal mode)
constexpr uint32_t DEFAULT_DELAY_MS = 150;

/// Reduced delay for faster demonstrations when needed
constexpr uint32_t FAST_DELAY_MS = 50;

/// No animation - immediate execution of all steps
constexpr bool NO_ANIMATION_MODE = false;

// =============================================================================
// OUTPUT VERBOSITY LEVELS
// =============================================================================

enum class VerbosityLevel {
    /// Level 0: Minimal output, only final result and basic status messages
    SILENT = 0,

    /// Level 1: Basic step-by-step visualization with minimal explanatory text
    BASIC = 1,

    /// Level 2: Detailed comparisons, swaps, and search operations
    DETAILED = 2,

    /// Level 3: Maximum detail including function call stacks for recursive algorithms
    MAXIMUM = 3
};

/// Default verbosity level (BASIC)
constexpr VerbosityLevel DEFAULT_VERBOSITY = VerbosityLevel::BASIC;

// =============================================================================
// COLOR CODES AND VISUALIZATION OPTIONS
// =============================================================================

using ColorCode = int8_t;

/// ANSI color codes for visualization output
enum class VisualColors {
    RESET   = 0,      // \033[0m - Reset all attributes
    
    /// Element states during sorting/searching
    DEFAULT = 1,      // Normal/neutral elements
    COMPARING = 2,    // Currently being compared
    SWAPPING = 3,     // Elements involved in a swap/exchange
    EQUALS   = 4,     // Equal values found (search)
    
    /// Algorithm-specific colors for merge sort visualization
    LEFT_SUBARRAY = 5,// Left partition of array
    RIGHT_SUBARRAY = 6,// Right partition of array
    
    /// Search algorithm indicators
    FOUND_POSITIVE = 7,// Target found in search
    FOUND_NEGATIVE = 8,// Target not found (search)
    
    /// General utility colors
    HIGHLIGHT = 9,    // Important elements or boundaries
    ERROR      = 10   // Error conditions
    
};

/// Enable/disable colored output based on terminal support detection
constexpr bool ENABLE_COLORS = true;

// =============================================================================
// BUFFER AND MEMORY SETTINGS
// =============================================================================

/// Temporary buffer size for merge sort operations (in bytes)
constexpr std::size_t MERGE_BUFFER_SIZE = 1024 * 8; // 8KB default

/// Stack depth limit for recursive algorithms to prevent overflow
constexpr int32_t MAX_RECURSION_DEPTH = 500;

// =============================================================================
// FEATURE FLAGS AND OPTIONS
// =============================================================================

/// Enable verbose output of function call stacks (for debugging/teaching)
constexpr bool ENABLE_STACK_TRACES = false;

/// Show array state after each major operation completion
constexpr bool SHOW_AFTER_EACH_OPERATION = true;

/// Display elapsed time for operations in milliseconds
constexpr bool DISPLAY_TIMING_INFO = false;

} // namespace config

#endif // CONFIG_HPP