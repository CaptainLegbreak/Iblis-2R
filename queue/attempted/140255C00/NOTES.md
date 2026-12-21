
## 2r-pty9 (claude), 2026-12-21 22:52:24Z

# 0x140255C00 notes (chat 2r-pty9)

Moves a small-buffer payload (tagged slot: bit 0 = heap pointer, inline room 0x28 bytes / align 8) from pFrom into
pOwner+0xA8, then clears pFrom; with no owner it only clears pFrom. Same family as 14006B8F0 / 14008F8C0.
candidate.cpp (v4) is 308 vs 307 bytes with every instruction in place except:
- the allocator call: retail `mov rcx, rax; ...; mov rax, [rax]; call [rax+8]`, ours loads the vtable into r9
  (virtual Alloc, vtable struct and the pfn local all give r9; the pfn local is worse);
- retail saves rsi into the home area after `test byte [rbx], 1`, ours before it.
Needed: the no-owner branch as its own `pFrom->Clear(); return;` (retail duplicates that check), Reset on the target
(destroy if any, then 14005F1C0 always) and Clear on the source (both only when there is an object).
