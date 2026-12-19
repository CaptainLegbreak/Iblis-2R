145-byte reset/state propagation routine matched from resident original code. Resets fields, clears flag32, restores unit float scales, then initializes selected controller entry state from Settings_077F30 when root type0 and flag16 permit it. Eight direct open callers.

First source145B/52diff; snapshot flags before stores and write later reduced13diff. Model unaligned+22C field as a genuine64-bit field in pack4 layout rather than two32-bit array entries: compiler scheduling becomes EQUAL. No volatility or verifier adjustment needed. All offsets inferred from target; established global Settings_077F30 prototype retained. Dry/scratch/logged checks pass.

Image authenticated against documented original95032 checksum using guarded compatibility runner; recovered ranges and residual zeros excluded. Target wholly covered, pinned compiler and setup self-test passed.
