# C++ Style Guide

- Use brace-list as the default variable-initialization method (e.g. `int x {0};`), except in cases where this is not possible (e.g. `vector<int> y(n, 0);`)
- 
# Language-Agnostic Style Guide

- Use descripive, meaningful variable names using pothole-case (e.g. `int num_files {0}`)
- All classes/structs should have descriptive function signatures and parameter names, or at the very least contain comment(s) above them explaining what it does, the inputs it takes, and the return values or exceptions it gives.