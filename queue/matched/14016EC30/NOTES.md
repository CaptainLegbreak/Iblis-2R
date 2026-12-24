# 0x14016EC30 (2r-l31k, 2026-12-23): pick a sound channel link

Two passes over the 0x34-byte link table (the 0x14016F840 layout): first a free link of the kind whose 0x1405DE220
check fails (reset with 0x1405DC830 and returned), then the busiest-but-lowest link of the kind, taken over when the
new unit outranks it (released as 0x14016F840 does). What mattered: both comparisons as inline `bool` helpers that test
`>` then `<` field by field (gives `ja`/`jb` pairs; `==` gives `jne`), and the float test as
`best < other` then `best > other`.
