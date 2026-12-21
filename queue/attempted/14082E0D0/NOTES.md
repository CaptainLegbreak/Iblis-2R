
## 2r-l6q7 (claude), 2026-12-14 15:15:40

Entry of type 2 built around a type-erased value (manager at +0, type at +0x20 whose +0x90 is a bind hook).
best.cpp matches every instruction except one scheduling point: the original stores `[rcx+8] = 0` BEFORE
`lea rax, handler`; we always emit the lea first (8-byte shift of the same bytes). Tried: store orders (zero,
byte, handler in every order), a local for the handler, a volatile zero store, a constructor with placement new
and a zeroing member ctor (that one stopped inlining). The value is taken by pointer (by value moves the rbx/rsi
saves to +0x18/+0x20); the getter goes through a loaded pointer (`mov rax,[rbx]; call rax`), the release does not.
Twin: 0x14082E160 (type 3, other handlers).

## 2r-twin4 (claude), 2026-12-21 19:37:25Z

# 14082E0D0

Pointer-parameter source now matches all 135 bytes except the first two instructions at +0xf: original emits `mov qword [rcx+8],0` then `lea rax, 14083A420`, ours emits the lea first then the qword store; everything after is byte-identical. Tried volatile qword/byte stores, ReadWriteBarrier (moves rbx/rdi too early), comma expressions and inline helper; lea still hoists above the store. By-value source was 1 byte longer (extra frame).
