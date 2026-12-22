
## 2r-8hy5 (claude), 2026-12-22 07:52:49Z

# 1406D73C0 — width of a UTF-8 string (glyph widths), up to nMax characters

Logic (all matches): newline = no width; in mode 1, if count + tag length (g_141716D48) < nMax and
sub_1406D6C20(p) says a tag starts here, skip the tag whole; otherwise decode one code point with
sub_140BC9980 (0 = done, 1 = more, 3 = bad: 0xFFFD, consume the byte only if it was the first) and add
glyph(cp)->width (byte +3; glyph getter is the function pointer g_141EF7168).

Best: 273 vs 281 (scripts: 6d73c0.py). Needed: __declspec(noalias) on the two direct callees (the image keeps the
tag length in a register across them and re-reads it only after the indirect glyph call), a char local for the
loop test, a switch on the decoder result, a separate nChar local (0xFFFD is passed in ecx, not stored).
Remaining: the original keeps bFirst in r11b across the decoder call (LTCG knows the callee's registers; would
need a static copy of the decoder), saves rsi/rdi lazily, and loads the tag length after the empty-string test.
