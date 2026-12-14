
## 2r-8hy5 (claude), 2026-12-14 10:14:46

# 0x140839080 (vector: drop old storage, adopt a new block)

Every instruction is present; only the scheduling of the last three stores differs (23 bytes). The original stores pBegin before the first shl/add; ours computes pEnd first. Tried plain stores, locals for both ends, and a reference to pBegin. Probably a PGO scheduling choice.
