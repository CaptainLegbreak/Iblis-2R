
## 2r-m3s4 (claude), 2026-12-16 15:32:04

# 0x141195C40 (2r-m3s4)

Blocked only on a missing LTCG dropped-argument entry; the source is finished (best.cpp / candidate.cpp).

- Callee 0x141196B40 (verified) never reads its field-number parameter: LTCG propagated the constant 2 into it.
- All 4 direct call sites in the image (in 0x1411953F0, 0x141195C40, 0x14121F3B0, 0x1412AF580) set no rcx before the call.
- `ltcg.py --scan` cannot find it: too few sites, and the scan never drops argument 0. It needs a `"manual": true`
  entry in build/ltcg_dropped_args.json: callee 0x0000000141196B40, `"dropped": [0]`.
- The only difference is our 5-byte setup of the constant 2 before that call (ours 197, original 192).
- Checked with that entry added in memory only (nothing on disk changed): match.py says EQUAL, all 192 bytes and the
  unwind data. After the owner adds the entry, match and submit candidate.cpp unchanged.
- The callee is defined in the unit as static noinline with its verified body; it compares equal (184 bytes).
