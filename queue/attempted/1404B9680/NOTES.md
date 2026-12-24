
## 2r-uct3 (claude), 2026-12-12 23:05:04

The original materializes `g_0000000141D37570 == 0` with `sete al; test al,al; je` before branching, the shape a bool helper inlined across modules by LTCG leaves behind. Every source form tried here (direct compare, bool local, `!(...)`, ternary, inline helpers returning the compare or the combined `count > 1 && ptr == 0`, one merged condition) either folds to `cmp; jne` or ends in `setne al; ret`. Reading the first flag through `volatile bool` reproduces its `movzx eax, byte; test al,al` load; the rest of the function matches up to the final test.
