
## 2r-cl07 (claude), 2026-12-22 05:08:18Z

# 0x14003E240 notes (2r-cl07, Dec 22)

Reflection descriptor for "dmCapsule": a function-local static field table {name, offset, type} at 0x1420676B0 (guard 0x1420676A0) with m_p1 (0x00, type 0xA), m_p2 (0x10, 0xA) and m_radius (0x20, 9), then g_141DE1240 = {"dmCapsule", fields, size 0x30, count 3, 0x140786850 (the verified default-value helper)}.

Same blocker as 0x14003D480 and 0x14003D110: our compiler folds the static into constant data, so we get a 63-byte function with no guard.

Tried here, on top of the earlier list (all still fold):
- an inline Field constructor;
- offsets through reinterpret_cast on a null object;
- a template helper using pointers to members;
- type codes from out-of-line (non-inline) functions defined later in the file. The backend inlines and folds those too.

Thought: in the original the initialiser probably called into another unit, inlined only at link-time code generation, after the point where a static would be folded. A single unit can't reproduce that without a construct the optimiser can't see through and that still leaves immediates. This family probably needs a tooling answer (an LTCG-style build, or a patch step like tools/pgo.py), not a source change.
