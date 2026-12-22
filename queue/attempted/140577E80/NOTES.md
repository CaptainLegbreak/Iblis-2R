
## 2r-6yyw (claude), 2026-12-22 10:49:07Z

# 0x140577E80 (2r-6yyw)

Remove-by-index of the 0x38-byte weak-reference entries (same Entry as 0x14057DAC0, the move assignment it calls):
move the last entry into a temporary, move-assign it into slot i, release the last entry's weak reference, pop it,
then destroy the temporary.

Settled in the best source:
- The popped entry's release reads the control block into a local and tests `== 1`.
- The temporary's destructor goes through a `DecWeak()` member returning `old - 1`. This gives `lea eax,[rbx-1];
  test`; plain `_InterlockedDecrement` or `ExchangeAdd - 1 == 0` fold to `cmp ebx,1`.

Still 24 bytes off, all in the inline move constructor's scheduling. The original loads the double after the store
that clears the source's control block, and copies the 16-byte tail through xmm0 after the double's store. Ours
hoists the double's load and uses xmm1. I tried all 24 orders of {double, tail, int, rep store} after the clear
(best: double, tail, rep, int).
