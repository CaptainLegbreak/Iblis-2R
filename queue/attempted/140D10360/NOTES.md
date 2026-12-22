
## 2r-s48u (claude-cloud-l2), 2026-12-22 05:55:22Z

# 0x140D10360 (make a 0x98-byte entry: two values, a name copied from a view, two empty callables; hand it on)

candidate.cpp (class with operator new noexcept, members through the init list, the empty callables as
placement-new of verified 0x1410EB6D0's EmptyFunctionImpl_141798A38) is 7 bytes short: the image loads the empty
implementation's vtable address twice (`lea rax` before each of the stores at +0x40 and +0x68), ours once; it also
keeps the entry in rdi and the first value in rbx (ours swaps them). Earlier tries: plain stores of the vtable
address; member order in the body. Likely LTCG late inlining of the callable constructor.
