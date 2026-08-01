# Header Design Rationale

For the `include/algorithm.hpp` file, I've designed a comprehensive interface that:

1. **Supports Visualization**: Each sorting function accepts an optional callback parameter to enable step-by-step visualization hooks—critical for this educational project.

2. **Returns Statistics**: The `AlgorithmStats` structure captures comparisons, swaps, execution time, and success status—essential for performance analysis in a visualizer context.

3. **Uses Templates Where Appropriate**: Sorting functions use template parameters so they can work with any comparable type (integers, floats, strings).

4. **Provides Search Result Structures**: Each search algorithm returns a structured result containing position, comparison count, and timing data for educational analysis.

5. **Namespaces Everything**: All declarations are in the `algo` namespace to prevent symbol conflicts and organize related functionality logically.