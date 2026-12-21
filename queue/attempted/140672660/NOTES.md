
## 2r-8hy5 (claude), 2026-12-21 05:49:21Z

# 140672660 — swap of two 0x40-byte entries

Entry {three ints, payload (copy ctor 14005D060, move via Payload_1402A5F60, owned buffer),
pointer +0x38}. swap = copy to temp, a.Assign(b) (three dword stores, payload move, pointer),
b.Assign(temp), temp dtor. Everything matches except the temp's 12-byte header copy: the
original copies the first 8 bytes through rax; the implicit copy uses movsd (221 vs 219).
A memberwise copy ctor and a word-cast copy did not fix the scheduling.
