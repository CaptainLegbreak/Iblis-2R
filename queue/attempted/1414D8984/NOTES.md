
## 2r-lym7 (claude), 2026-12-12 23:45:21

Prebuilt runtime code: wide ctype do_toupper loop calling _Towupper on each char. Ours shrink-wraps the rsi save inside the loop guard and pads the loop with a 2-byte nop; the original saves rsi in the prologue and has no padding. A different compiler build, not a source difference.
