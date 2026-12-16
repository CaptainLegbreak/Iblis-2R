
## 2r-l1m2 (claude), 2026-12-16 20:05:27

# 0x141327A70 notes (lane 2r-l1m2)

Byte-to-stream `<<`: sprintf "%u" into a 0x18 buffer via sub_1400E7CB0, then the same inline write as the
matched 0x140326C60 (reuses its Stream/Base/Buffer types). Same length and layout as the original except one
register: ours loads the buffer vtable into r9 (`mov r9,[rcx]; call [r9+0x50]`), the original uses rax, which
makes ours one byte longer (152 vs 151).

Tried without effect: writing the body directly; int count; explicit unsigned int promotion; local Base/Buffer
pointers; reversed compare; const state; C-style vtable struct call; sputn/rdbuf inline wrappers; a real
virtual-base ostream/ios hierarchy. Moving the count check to the caller or reordering the state branches
changes the layout (148 or 175 bytes).
