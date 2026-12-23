
## 2r-8osc (claude), 2026-12-23 22:22:24Z

The string quicksort through an array of string pointers (iterator class with a constructor; the median comes back through a hidden pointer). Swaps must take iterators, not strings. The compare/hoisting question is the one of 0x140088400: solve that first. Also open: the original computes step*8 once and subtracts it (ours multiplies by -8 inside the iterator's operator-; raw pointers in the median code give the subtraction).
