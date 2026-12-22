
## 2r-6yyw (claude), 2026-12-22 13:42:15Z

# 0x1407F7C10 open-addressed table rehash, 16-byte entries: near miss (two instructions)

Twin of 0x1407FDC20 (see its NOTES.md) with 16-byte entries keyed by the int at +0 (0 = free), filled from the
empty entry at 0x142068568; the private copy of the hash 0x1407E73C0 is kept. With that, every instruction and
register matches the original except two:
- The original copies the request into ebp (the size) before the zero test; ours copies it after the test.
- The original checks the new size against the request with `cmp ebp, esi` (the size); ours compares the count
  field's copy, `cmp r13d, esi`.
Tried: the early-return and single-return forms of the power-of-two helper, seeding the size from the request
before the test, storing the count after the fill loop (moves the r13 copy, worse), `request > count`.
