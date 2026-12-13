Lessons from chat 2r-5d28 (each byte-equal):
- **IsEqualGUID is memcmp.** A GUID test as `mov rax,[rdx]; cmp rax,[iid]; jne; mov rax,[rdx+8]; cmp rax,[iid+8]`
  (register on the left) is `!memcmp(&a, &b, 16)`, the SDK's IsEqualGUID; comparing two qword members gives
  `cmp [rdx], rax` with the IID loaded first. 0x140BBF320 (a COM QueryInterface that forwards to its outer object).
- **The event sink at 0x141EBC5B8 is a member of a global holder.** `g.pSink->Post(hash, kind, id, data, ctx)`
  schedules as the original (pContext stored first, the global loaded straight into rcx); a plain global pointer
  hoists the load and reads the vtable into r10 (50 bytes vs 46). 20 siblings, 0x1412ACE10..0x1412C28F0.
- **A static array's dynamic initializer** (`lea rdi,[array]; mov ebx,N; loop: call ctor; add rdi,size; sub rbx,1`)
  is array placement new of a class whose constructor carries the marker: `new (g_array) T[N];`. A hand-written
  loop swaps rbx and rdi. 0x14002CAA0 and four more.
- **A struct returned by value into a temporary passed on** (`lea rcx,[rsp+0x20]; call f; mov rdx,rax; call g`) has
  no /GS cookie when the type has a user constructor and no array: `g(x, f(...))`. 0x140D1D260.
- **xchg byte [m], al with al = 1** is `_InterlockedExchange8(&b, 1)` declared `extern "C"` with `#pragma intrinsic`.
  0x140C57480.
- **A duration-like conversion that keeps `xor eax,eax; imul rax,rax,K`** on the empty path:
  `T t = bSet ? m : T{0}; return Convert(t);` with Convert inline. 0x1414FE740.
- **setcc into an int return** (`xor eax,eax; cmp byte [m], al; setne al`): return type `int`, `return b != 0`.
  0x141508170.
