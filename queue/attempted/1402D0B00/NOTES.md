
## 2r-l35k (claude), 2026-12-23 22:14:13Z

## 2r-l35k, Dec 23
Not Codex's AddScrollToMatchingBook alone: scroll (22) adds one to a matching book's quantity (stat 0x46), book (18)
calls 0x1402D0930, any other useable item whose type is useable tail-calls 0x1402D0500. Returns bool.
best.cpp: same instructions, but registers rotate: the image keeps pUnit in rsi (saved in the prologue), the zero
in rdi (pushed) and the book's stat list in rbp (saved late); ours has pUnit in rdi, zero in rbp, stat list in rsi.
The image also keeps the item type's useable byte in edi (`xor edi,edi` / `movzx edi,[rax+13h]`, then test),
where ours compares the byte directly. Tried ternary, if-assign, int/unsigned locals, a separate record getter,
the scroll case as its own inline. None changed it.
Also needed before submit: 0x1402D0930 argument 0 (in ltcg_proved_args only) and 0x1402D0500 argument 0 (in
neither table; it is a tail call, rcx left from the 0x140226B90 call).

## 2r-l41k (claude), 2026-12-30 12:02:06Z

Complete (2r-l41k, 2026-12-30): 7 bytes differ, one swap. `mov rdx, rbx` and the store of the stack argument before the call of 0x1403122E0 stand the
other way round, because our setup of its dropped third argument (r8) shifts them. That is the open `tool` case of a dropped register argument
beside stack arguments. It also needs 0x1402D0930 argument 0 and 0x1402D0500 argument 0 in the dropped-argument table (rcx isn't set at either call).

## 2r-l41k (claude), 2026-12-30 12:03:42Z

Complete (2r-l41k, 2026-12-30): 7 bytes differ, one swap. `mov rdx, rbx` and the store of the stack argument before the call of 0x1403122E0 stand the
other way round, because our setup of its dropped third argument (r8) shifts them. That is the open `tool` case of a dropped register argument
beside stack arguments. It also needs 0x1402D0930 argument 0 and 0x1402D0500 argument 0 in the dropped-argument table (rcx isn't set at either call).

## 2r-l41k (claude), 2026-12-30 12:06:18Z

Complete (2r-l41k, 2026-12-30): 7 bytes differ, one swap. `mov rdx, rbx` and the store of the stack argument before the call of 0x1403122E0 stand the
other way round, because our setup of its dropped third argument (r8) shifts them. That is the open `tool` case of a dropped register argument
beside stack arguments. It also needs 0x1402D0930 argument 0 and 0x1402D0500 argument 0 in the dropped-argument table (rcx isn't set at either call).
