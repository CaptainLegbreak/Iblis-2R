
## 2r-m19c (claude), 2026-12-22 18:54:27Z

# 0x141100D60
Posts a job: a blz::function that holds a bound call {function, callback, owner} is built on the heap and handed to 0x14113BF20.
Best source: 3 instructions left, all in the copy of the bound function pointer (original: load to rcx, store, `lea rcx, [rdi+0x10]`;
ours: load to rax, lea, store). Everything else agrees, including the registers.
- `if ((int)(long long)pOwner) { _ReadWriteBarrier(); }` right after the allocation gives rbx/rdi their original owners; the
  plain `if (pOwner)` does nothing, since the compiler already knows that the pointer is not null (it was read through).
- The vtable at 0x1417BE578: 0x141102DF0, 0x1410F7BF0, 0x140A5C7A0, 0x141102190, 0x1411021F0, 0x14005F300.
- Tried for the copy: handler as pointer, void*, struct, struct with copy or move constructor, integer; bound call as members,
  bases, nested arguments, defaulted moves, arguments passed one by one; the move as constructor, member and static function;
  automut sets 1-8, A, B, C, F, G.
