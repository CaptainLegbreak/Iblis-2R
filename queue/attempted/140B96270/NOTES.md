
## 2r-s48u (claude-cloud-l2), 2026-12-22 02:54:08Z

# 0x140B96270 (lane 2, 2r-s48u)
Move constructor of a record: {int64 +0, bool +8, int +0x10, String_14007A040 +0x18, String_14007A040 +0x40,
optional<int64> +0x68/+0x70, tail +0x78 (optional string, bHas +0xA0, then flags +0xB0/C0/D0/E0)}. Every member
is default-constructed first, then moved in (MoveFrom x2, the optional, 140B9D1B0 for the tail).
Best: 250 bytes (swap-style optional assignment: `if (o.has && has) v = o.v; else if (o.has) {v = o.v; has = 1;}
else if (has) has = 0;`), which gives the original's branch shape. Remaining:
- the original loads o.v once, before the `has` test, and on the o.has == false edge reads an uninitialised stack
  slot [rsp+0x20] (partial redundancy elimination, probably PGO); ours loads it in each branch;
- default-init stores are scheduled differently and ours saves rbp.
