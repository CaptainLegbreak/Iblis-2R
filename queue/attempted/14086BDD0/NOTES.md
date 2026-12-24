
## 2r-8hpw (claude), 2026-12-19 21:06:16

# 0x14086BDD0: renderer's per-thread recording context (thread_local), returned under a shared lock

best.cpp has the whole function and is structurally the same as the original:
- function-local `static thread_local` context (TLS 0x144 guard bit, storage at 0x150, __tlregdtor whose thunk
  runs the 0x1409A2070 destructor on the member at +0x18);
- three one-pointer slots zeroed then constructed (0x140772850), the 0x1409A1FF0 object at +0x18;
- first use: three recorders, each allocated under a static SRW lock (thread-safe static, InitializeSRWLock + an
  empty destructor through atexit) from the default allocator (0x141E3F510 / vtable 0x14169B820), each built with
  the device's CreateCommandAllocator (slot 26), ResetAllocator (slot 28), CreateCommandList (slot 21);
- then under the renderer's lock at +0x1408 the current frame's recorder is reset and the context is pushed onto the
  small vector at +0x1410 (8 inline slots, blz push_back with self-insertion guard and 1.5x growth);
- returns {context, &lock at +0x1468, true} after AcquireSRWLockShared.

Levers found: desc structs need user constructors (no /GS cookie); the second desc must be 16 bytes (it goes in the
frame at rsp+0x30, not a home slot); `if (p) new (p) Recorder(this)` keeps the allocation result in one register;
CopyRange as a separate inline helper stops the reload of pData/nSize in the copy loop.

Left: rsi and rdi are swapped throughout (original keeps `this` in rsi; ours in rdi, with the slot-ctor counter,
the allocation and the vector data in rsi). A free function with an explicit out pointer did not change it;
placement `new T[3]` on the slots added a null test and was worse. Also small: the grow's `mov rax,r10` is
scheduled earlier, loop-head padding, and the result stores' order at the end.
