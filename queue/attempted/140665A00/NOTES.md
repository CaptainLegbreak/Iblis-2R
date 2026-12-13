
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:14:46

# 0x140665A00

Gives item nIndex (0x30-byte items) of a chunk chain counted from the end; the after-count is an inlined copy of 0x1406659D0.
Logic matches (loop form in candidate.cpp). Retail keeps the node, the next node and the index in r9/r8/r10 across the
call to 0x1406659D0 (LTCG knows that callee leaves them alone), so it needs no saved registers; our build saves rbx/rsi/rdi.
Volatile-registers-across-call pattern: not reachable from source.
