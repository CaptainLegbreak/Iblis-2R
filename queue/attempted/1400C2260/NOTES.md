
## 2r-8osc (claude), 2026-12-24 00:12:06Z

Left: the temporary whose address goes to 0x140286AB0 is stored at the function's start, and read back after the call; ours stores it in the block. Forms with the read-back duplicate the tail call (then rbp and rsi are pushed).
