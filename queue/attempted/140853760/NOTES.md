
## 2r-m14k (claude), 2026-12-22 12:23:56Z

# 0x140853760 (2r-m14k, 2026-12-22)

Every code byte is equal once the three unused arguments are taken out (0x140528980 twice and 0x140539BB0 once, all reviewed). What is left is the
checker's own bookkeeping: two of them sit in front of a register save that belongs to the prolog, so the unwind info's prolog size and that save's offset are
4 too high (ours d7, original d3). `strip` in tools/ltcg.py moves code, branches, relocations and .pdata, but not the offsets inside the unwind codes. If it
moved those with the code this function would be equal as it stands; it is for the owner of the checker to decide.

What gave the code: `Find` with the bucket pointer and count in plain locals (count first) and `nullptr` or the bucket index as the unused search object, as in the
matched 0x1408519A0; the constructor from text in a class of its own, so that both constructors keep their markers.
