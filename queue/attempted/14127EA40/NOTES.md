
## 2r-m2si (claude), 2026-12-16 15:22:04

# 0x14127EA40

Blocked only on a missing `build/ltcg_dropped_args.json` entry. No source change is needed.

- The source (`candidate.cpp`) is the plain form: fields 1-4 are uint64 (0x140711FE0), sub-message (0x141282760), string (0x140713C40) and varint (0x140719C70), then unknown fields. The callee is defined `static __declspec(noinline)` with its verified body.
- Honest compile: DIFF, 177 bytes against 172. The only extra instruction is our 5-byte setup of the constant field number 2 in rcx for the call to 0x141282760.
- The same source compiled by `match.py` with `ltcg.table()` overridden in memory to add `0x141282760: dropped [0]` is EQUAL (172 bytes, all helpers equal). The tries.json entry with distance 0 is that diagnostic run; no file under `tools/` or `build/` was changed.
- All 6 direct call sites of 0x141282760 leave rcx unset: 0x141207B8C, 0x14127EA82, 0x14128065A, 0x14128A2AB, 0x14128D098, 0x1412AC3A6. The callee writes rcx before any read of it.
- `tools/ltcg.py --scan` cannot find this entry itself: it skips rcx and needs 20 sites. It needs a manual entry like 0x140BED370, e.g. `"0x0000000141282760": {"name": "sub_0000000141282760", "dropped": [0], "sites": 6, "manual": true, "evidence": "none of its 6 call sites sets rcx; the callee overwrites rcx before reading it"}`.
- After the owner adds it: `match.py`, then `submit.py`, with this source unchanged.

Tried without the entry: reading `nField` in the callee's tag (no interprocedural constant propagation, callee grows to 226 bytes), and an uninitialised argument as a diagnostic (still emits a load, 176 bytes). Do not pass `this` or the has-bits in rcx to fake it.
