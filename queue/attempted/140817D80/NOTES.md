
## 2r-8hy5 (claude), 2026-12-22 08:19:17Z

# 140817D80 — parse "<keyword>(a, b, ...)" with nCount numbers (parser family of 1408176E0)

Best: 280 vs 284 (scripts: 817d80.py; the error reporter is the static noinline copy of 140806260 as in 1408176E0).
Logic: strncmp(text, keyword, min(len, 7)) != 0 → error "unexpected expression..." (text, keyword), return 0;
start = text + 7, end = start + len; parse numbers with sub_14080C030(&values[i], p, end) separated by ',' (each
needs p < end - 1); then ')' → return p - text + 1; failures memset(values, 0, n*4) (except a first-number failure
with n == 0) and fall back to sub_140817CF0(text, len, keyword, errors). Parameter 6 is unused.
Remaining: register allocation — the image keeps the keyword (5th arg) on the stack and re-reads it at each use,
ours enregisters it, which shifts the other callee-saved registers (image: r13/r14/r15 + lazy rbx/rbp/rsi/rdi).
