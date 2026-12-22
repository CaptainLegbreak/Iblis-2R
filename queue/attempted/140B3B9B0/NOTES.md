
## 2r-uct3 (claude), 2026-12-22 03:40:47Z

# 0x140B3B9B0 — find an entry (0xB0 bytes each) by name in a table (+0x20 entries, +0x28 count)

Best source: candidate.cpp (logic agrees; 340 vs 325 bytes).

- With a non-empty name: first entry whose +0x10 flag is set and whose name (null -> "" at 0x1415F6C40) equals it.
  With no name: every entry must equal entry 0's name (else null); returns the last flagged entry.
- Name equality is not the strcmp intrinsic: an inline loop over unsigned chars kept as ints, key[0] hoisted,
  `while (c1) { if (c1 != c2) fail; c1 = a[i]; c2 = b[i]; }` with the name indexed off the key pointer
  (`movzx eax, [r8+rcx+1]` after `sub r8, rcx`).
- The found path is `pResult = pEntry; break;` then return pResult (orig sets r11 then returns it); the name is
  computed before the flag test.
- Remaining: the original re-materialises `lea r8, [""]` inside each loop; ours hoists it into r14/r15 (extra
  push). Also the compare loop's pointer form differs slightly. Tried index (int/u64) and pointer forms of the compare,
  a shared index, an if-form Name().
- Family: loop-invariant placement / register assignment. Hand back.
