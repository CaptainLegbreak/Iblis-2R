# 0x1401AC580 (2r-l31k, 2026-12-23): pick a sound channel link

Two passes over the 0x34-byte link table (the 0x1401AD190 layout): first a free link of the kind whose 0x14064DB40
check fails (reset with 0x14064C150 and returned), then the busiest-but-lowest link of the kind, taken over when the
new unit outranks it (released as 0x1401AD190 does). What mattered: both comparisons as inline `bool` helpers that test
`>` then `<` field by field (gives `ja`/`jb` pairs; `==` gives `jne`), and the float test as
`best < other` then `best > other`.
