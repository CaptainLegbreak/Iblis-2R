
## 2r-m14k (claude), 2026-12-22 13:11:42Z

2r-m14k: ported from the solved 0x1402C13B0; one pair of instructions swapped, nothing else. Before the call of 0x1407D2F30 the original loads the table (rcx, from the data tables record) and then the packed code from the stack (edx); ours loads the code first. 0x1402ADF20, 0x1402C0850, 0x1402ECE70 and 0x1402ED5E0 have the same order at that call. Tried without effect: the code as a union, a char array, a class built from the text, by value and by reference; the table read into a local first; one and two inline layers around the call.
