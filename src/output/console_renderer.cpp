#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include "config.hpp"

namespace console_renderer {

// ANSI Color codes and escape sequence constants
const std::string RESET = "\033[0m";
const std::string BOLD = "\033[1m";
const std::string DIM = "\033[2m";
const std::string UNDERLINE = "\033[4m";

// Color definitions using ANSI escape codes
namespace colors {
    const std::string BLACK   = "\033[30m";
    const std::string RED     = "\033[31m";
    const std::string GREEN   = "\033[32m";
    const std::string YELLOW  = "\033[33m";
    const std::string BLUE    = "\033[34m";
    const std::string MAGENTA = "\033[35m";
    const std::string CYAN    = "\033[36m";
    const std::string WHITE   = "\033[37m";

    // Bright colors for better visibility
    const std::string BRIGHT_RED     = "\033[91m";
    const std::string BRIGHT_GREEN   = "\033[92m";
    const std::string BRIGHT_YELLOW  = "\033[93m";
    const std::string BRIGHT_BLUE    = "\033[94m";

    // Background colors (for future use)
    const std::string BG_BLACK   = "\033[40m";
    const std::string BG_RED     = "\033[41m";
    const std::string BG_GREEN   = "\033[42m";
}

// State enum for array elements during visualization
enum class ElementState {
    NORMAL,      // Default state
    HIGHLIGHTED, // Currently being compared or processed
    SORTED,      // Already in final position
    SWAPPING,    // Being swapped between positions
    COMPARING,   // Part of a comparison operation
    ERROR        // Indicates an error condition
};

// Structure to hold element state information
struct ElementInfo {
    int value;
    ElementState state = ElementState::NORMAL;
    char display_char;  // Character for visualization (for small values)
    
    ElementInfo(int val, ElementState s = ElementState::NORMAL) 
        : value(val), state(s) {}
};

// Helper function to get color string based on element state
std::string getStateColor(ElementState state) {
    switch(state) {
        case ElementState::SORTED:
            return colors::BRIGHT_GREEN;
            
        case ElementState::SWAPPING:
            return colors::YELLOW;
            
        case ElementState::COMPARING:
            return colors::CYAN;
            
        case ElementState::HIGHLIGHTED:
            return colors::MAGENTA;
            
        default:  // NORMAL, ERROR
            return RESET;
    }
}

// Helper function to get background color for sorted elements
std::string getStateBackground(ElementState state) {
    switch(state) {
        case ElementState::SORTED:
            return colors::BG_GREEN + colors::WHITE;
            
        default:
            return "";  // No special background by default
    }
}

// Function to format a single array element for display
std::string renderElement(int value, ElementState state) {
    std::ostringstream oss;
    
    // Apply color based on state
    oss << getStateColor(state);
    
    // Handle large values - show first and last digits with ellipsis
    if (value >= 100 || value <= -100) {
        char sign = value < 0 ? '-' : ' ';
        int absVal = std::abs(value);
        
        oss << sign;
        
        // Show middle two digits of large numbers for compact display
        if (absVal >= 10000) {
            oss << "..." << (value > 0 ? "" : "") 
                << value / 100 % 10 << "." << absVal % 10;
        } else {
            // For smaller large numbers, show with padding
            std::string str = std::to_string(value);
            if (str.length() > 4) {
                oss << "..." << str.substr(str.length() - 3);
            } else {
                oss << value;
            }
        }
    } else {
        // Small values can be displayed with a character representation
        char displayChar = (value < 0 ? 'o' : 
                          (value == 0 ? '.' : 
                           ((value % 10) + 'a')));
        
        oss << value;
    }
    
    oss << RESET;
    
    return oss.str();
}

// Function to render a separator line between array elements
std::string renderSeparator(int width = 2) {
    std::ostringstream oss;
    for (int i = 0; i < width; ++i) {
        oss << "─";
    }
    return oss.str();
}

// Function to create a formatted array display line
std::string renderArrayLine(const std::vector<ElementInfo>& elements, 
                            int currentIdx = -1,
                            bool showIndices = true) {
    if (elements.empty()) {
        return "[]";
    }
    
    std::ostringstream oss;
    size_t totalWidth = 0;
    
    // Calculate required width for each element including separator
    int sepWidth = 2;  // Width of the separator line
    
    for (size_t i = 0; i < elements.size(); ++i) {
        std::string elemStr = renderElement(elements[i].value, 
                                           elements[i].state);
        
        if (!elemStr.empty()) {
            totalWidth += sepWidth + elemStr.length() - 1;
            
            // Add separator before element (except for first one)
            if (i > 0 || showIndices && i == 0) {
                oss << renderSeparator(sepWidth);
            }
        } else {
            totalWidth += sepWidth + 4;  // Default width for empty/error
        }
    }
    
    // Add final separator if needed
    if (!showIndices || elements.size() > 0) {
        oss << renderSeparator(sepWidth);
    }
    
    return oss.str();
}

// Function to create a status bar showing current operation
std::string renderStatusBar(const std::string& title, 
                            int progress = 0,
                            int totalSteps = 1) {
    if (totalSteps <= 0) totalSteps = 1;
    
    double percent = static_cast<double>(progress) / totalSteps * 100.0;
    int barWidth = 20;
    int filledWidth = std::max(1, static_cast<int>(barWidth * percent / 100.0));
    
    std::ostringstream oss;
    oss << colors::CYAN << "[";
    for (int i = 0; i < barWidth; ++i) {
        if (i < filledWidth) {
            oss << "=";
        } else {
            oss << " ";
        }
    }
    oss << "]";
    
    return oss.str();
}

// Function to render a step message with timestamp-like info
std::string renderStepMessage(const std::string& action, 
                              const std::vector<ElementInfo>& elements) {
    if (elements.empty()) {
        return "Empty array: " + action;
    }
    
    // Find min and max for range display
    int minVal = elements[0].value;
    int maxVal = elements[0].value;
    for (const auto& elem : elements) {
        if (elem.value < minVal) minVal = elem.value;
        if (elem.value > maxVal) maxVal = elem.value;
    }
    
    std::ostringstream oss;
    int rangeWidth = 10;
    char signMin = minVal < 0 ? '-' : ' ';
    char signMax = maxVal >= 0 && maxVal != INT_MAX ? '+' : ' ';
    
    // Format range with padding
    std::string minStr = (minVal == INT_MIN) ? "MIN" 
                                : (signMin + std::to_string(minVal));
    if (minStr.length() > rangeWidth - 1) {
        minStr.resize(rangeWidth);
    } else {
        while (minStr.length() < rangeWidth - 1) {
            minStr += ' ';
        }
    }
    
    std::string maxStr = (maxVal == INT_MAX) ? "MAX" 
                                : (signMax + std::to_string(maxVal));
    if (maxStr.length() > rangeWidth - 1) {
        maxStr.resize(rangeWidth);
    } else {
        while (maxStr.length() < rangeWidth - 1) {
            maxStr += ' ';
        }
    }
    
    oss << colors::GREEN;
    oss << "Range: [" << minStr.substr(0, rangeWidth - 2) 
        << ", " << maxStr.substr(0, rangeWidth - 2);
    if (maxVal == INT_MAX || minVal == INT_MIN) {
        oss << "]";
    } else {
        oss << "]";
    }
    oss << RESET;
    
    return action + ": " + oss.str();
}

// Function to clear the console screen
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    std::cout << "\033[2J\033[H";
#endif
}

// Function to move cursor to specific position (for animations)
void moveToPosition(int x, int y = 1) {
    // Note: This is a simplified version. Full terminal control may need platform-specific handling.
#ifdef _WIN32
    COORD coord;
    coord.X = x;
    coord.Y = y - 1;  // Windows uses 0-based for SetConsoleCursorPosition
    HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hStdout != INVALID_HANDLE_VALUE) {
        SetConsoleCursorPosition(hStdout, coord);
    }
#else
    std::cout << "\033[" << y << ";" << x + 1 << "H";
#endif
}

// Function to hide cursor (useful during animations)
void hideCursor() {
#ifdef _WIN32
    HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hStdout != INVALID_HANDLE_VALUE) {
        DWORD mode;
        GetConsoleMode(hStdout, &mode);
        SetConsoleMode(hStdout, mode & ~ENABLE_MOUSE_INPUT);  // Hide cursor bit varies by system
    }
#else
    std::cout << "\033[?25l";
#endif
}

// Function to show cursor (restore after animations)
void showCursor() {
#ifdef _WIN32
    HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hStdout != INVALID_HANDLE_VALUE) {
        DWORD mode;
        GetConsoleMode(hStdout, &mode);
        SetConsoleMode(hStdout, mode | ENABLE_MOUSE_INPUT);  // Show cursor bit varies by system
    }
#else
    std::cout << "\033[?25h";
#endif
}

// Function to print a formatted array with state indicators
void printArrayWithStates(const std::vector<ElementInfo>& elements, 
                          int currentIdx = -1) {
    if (elements.empty()) {
        std::cout << colors::YELLOW << "[]" << RESET << "\n";
        return;
    }
    
    // Print each element on its own line for better visualization
    size_t width = 0;
    int sepWidth = 2;
    
    for (size_t i = 0; i < elements.size(); ++i) {
        std::string elemStr = renderElement(elements[i].value, 
                                           elements[i].state);
        
        if (!elemStr.empty()) {
            width += sepWidth + elemStr.length() - 1;
            
            // Print separator and element with index
            for (int j = 0; j < sepWidth; ++j) {
                std::cout << "─";
            }
            
            if (!elemStr.empty()) {
                std::cout << elemStr;
                
                // Add index below the element
                int padding = static_cast<int>(width - (sepWidth + elemStr.length()));
                for (int k = 0; k < sepWidth; ++k) {
                    std::cout << " ";
                }
                if (!elemStr.empty()) {
                    // Print index below element with proper alignment
                    int pos = static_cast<int>(width - sepWidth);
                    while (pos > 0) {
                        std::cout << "─";
                        --pos;
                    }
                    
                    // Calculate position for index text
                    if (!elemStr.empty()) {
                        size_t elemPos = width - sepWidth - elemStr.length();
                        
                        // Print index below the element
                        int idxPadding = static_cast<int>(width - 
                            (sepWidth + elemStr.length()));
                        while (idxPadding > 0) {
                            std::cout << "─";
                            --idxPadding;
                        }
                    }
                }
            } else {
                // Empty element placeholder
                for (int j = 0; j < sepWidth + elemStr.length(); ++j) {
                    if (!elemStr.empty()) break;
                    std::cout << "─";
                }
            }
        } else {
            width += sepWidth + 4;
            // Print placeholder for empty element
            for (int j = 0; j < sepWidth + elemStr.length(); ++j) {
                if (!elemStr.empty()) break;
                std::cout << "─";
            }
        }
    }
    
    std::cout << "\n\n";
}

// Function to print a detailed comparison step
void printComparisonStep(int leftIdx, int rightIdx, 
                         const ElementInfo& leftElem,
                         const ElementInfo& rightElem) {
    std::ostringstream oss;
    
    oss << colors::CYAN;
    oss << "Comparing: ";
    oss << renderElement(leftElem.value, leftElem.state);
    oss << " <==> ";
    oss << renderElement(rightElem.value, rightElem.state);
    oss << RESET;
    
    if (leftElem.value > rightElem.value) {
        oss << colors::RED << "\n  Result: LEFT > RIGHT" 
            << "(swap needed)" << RESET;
    } else if (leftElem.value < rightElem.value) {
        oss << colors::GREEN << "\n  Result: LEFT < RIGHT" 
            << " (order correct)" << RESET;
    } else {
        oss << colors::YELLOW << "\n  Result: EQUAL" 
            << "(no action needed)" << RESET;
    }
    
    std::cout << oss.str() << "\n\n";
}

// Function to print a swap operation message
void printSwapStep(int fromIdx, int toIdx, 
                   const ElementInfo& fromElem,
                   const ElementInfo& toElem) {
    std::ostringstream oss;
    
    oss << colors::YELLOW;
    oss << "SWAP: ";
    oss << renderElement(fromElem.value, fromElem.state);
    oss << " at index [" << fromIdx 
        << "] <==> ";
    oss << renderElement(toElem.value, toElem.state)