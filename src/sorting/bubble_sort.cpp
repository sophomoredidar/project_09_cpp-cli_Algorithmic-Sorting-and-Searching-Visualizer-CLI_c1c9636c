# Bubble Sort Implementation Analysis & Design Decisions

## Architecture Considerations

### 1. **Visualization Hook Interface**
I designed a callback-based hook system using `std::function` to allow external code to observe each step:
- **CompareCallback**: Triggered before each comparison (for educational logging)
- **SwapCallback**: Triggered after successful swaps (to show progress)
- **StepCallback**: Called at end of outer loop iterations

### 2. **Configurable Behavior**
The `BubbleSortConfig` struct allows runtime configuration:
- Enable/disable hooks via function pointers
- Set animation delays for visualization purposes
- Default to no-op callbacks when not needed

### 3. **Early Termination Optimization**
Implemented the standard bubble sort optimization - if a complete pass makes zero swaps, the array is already sorted and we can exit early. This improves average-case performance from O(n²) toward better scenarios.

## Key Design Decisions Explained

| Decision | Reasoning |
|----------|-----------|
| **Callback hooks** | Allows external visualization code to observe each step without modifying core algorithm |
| **Config struct** | Encapsulates all hook-related settings in one place for easy management |
| **Namespace isolation** | Prevents name conflicts with other sorting implementations |
| **Default no-op callbacks** | Makes the function safe to call even when visualization isn't needed |

## Performance Considerations

- **Time Complexity**: O(n²) worst/average, O(n) best case (already sorted)
- **Space Complexity**: O(1) - in-place sorting with minimal extra memory
- **Stability**: Stable sort (equal elements maintain relative order)