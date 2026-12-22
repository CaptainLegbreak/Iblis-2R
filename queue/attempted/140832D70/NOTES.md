
## 2r-cl07 (claude), 2026-12-22 11:42:21Z

# 0x140832D70

EnTT get_or_emplace for a one-int component (pool from Registry::Assure 0x140832EB0): when the entity is in the sparse set (page in range, page present, slot not 0xFFFFF) returns its value; otherwise pushes a zero (0x14059CBC0), inserts the entity (0x1405394F0), calls the construction delegates (+0x50..+0x58) with the registry and entity, and returns the new value. Same emplace as 0x1405563B0.

The original reads the sparse slot twice (masked check, then the index) through one byte offset kept in rdx, and keeps a copy of the entity in r8 whose low byte it reuses on the slow path. A volatile read on the check reproduces the double read (the candidate uses it, which is likely not the original source; an atomic or a separate accessor is more likely); what remains is that copy in r8/r13 and the frame (0x28 vs 0x20, r13 saved late).
