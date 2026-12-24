
## 2r-mkh0 (esk), 2026-12-16 21:28:35

Run-length groups of int32 IDs, skipnegative, paged512-entry slots, increments resource counters88/8C by run length with atomic exchange-add. Slot reloaded naturally between atomics. Five probes: original scalar grouping154B, moved next-index declaration155B, inline element getter155B, staged high/low indices154B, paged-slot reference helper154B. Original keeps idEAX/nextECX/dataR8; ours different live register roles, affecting length154/155 vs157. Best plain155B raw-array source restored, unused/diagnostic helpers removed. Need genuine grouping/slot source context. Guarded documented original image; recovered pages excluded.
