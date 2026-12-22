
## 2r-cx7a (claude), 2026-12-22 21:35:16Z

One instruction differs: after the name compare of the not-less branch the original sets the found node (mov rax,rbx) before the test and jumps straight to the common 'not inserted' exit; ours sets it in each arm. Everything else is equal. Needed: 0x1400BD060 defined static and noinline in the unit (r11 is kept across the call), the allocator called through its table entry in a local, and the found node in a union { Node* p; unsigned long long n; } (gives rax). In the less branch the found node is the previous node that the call returned. Tried: bool/int results, switch, one assignment (hoisted above the compare), struct and array holders.
