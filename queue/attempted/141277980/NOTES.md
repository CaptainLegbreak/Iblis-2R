
## 2r-8hy5 (claude), 2026-12-21 06:09:27Z

# 141277980 — ByteSize with a packed repeated uint32 and unknown fields

The original keeps r8/r10 live across the unknown-fields size call 0x140A6CFB0 (LTCG), the same blocker as
1407408A0 (see its notes): defining 140A6CFB0 static noinline gets the registers but match.py then compares the
helper. Owner item: a way to mark such a helper as a register-allocation stub. Released untried.
