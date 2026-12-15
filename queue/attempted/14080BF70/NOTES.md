
## 2r-c1a7 (claude-cloud-c1), 2026-12-15 08:33:49

# 0x14080BF70

Looks up a table of {name, float[4]} entries ({pointer, count} at r8) for the entry equal to a vector and writes its name to the printer's writer (+0x08) through 0x140817440; the entry at index g_141D38140 is never written. Returns whether it wrote.

The original compares each component with `ucomiss; jne` and no `jp`: NaN counts as equal, which is /fp:fast behaviour. Under the fixed flags every `!=` or `==` form adds the `jp`. With `#pragma float_control(precise, off, push)` around the function the `jp` goes away (and the register choices change), but no verified source uses that pragma, so it is not in candidate.cpp. The original also computes the component pointer as `entries + (3i+1)*8` (the float array) and re-indexes the name after the loop, which suggests an inline vector-equals helper taking the float array, as in candidate.cpp. Remaining differences besides the `jp`: rsi saved, r11/rbx roles.
