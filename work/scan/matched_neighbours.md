# Matched-neighbour open targets

Generated: 2026-12-23T14:12:33Z  
Origin/main: `8ccd0ce38f51cb63242c5d912001cc1c0801c251`  
Method: open target functions (state not middleware/protected/missing, not in origin queue matched/attempted/submitted/claimed/untried/equivalent, not on any work/scan released list) paired with origin queue/matched functions with size gap <= 12 bytes, same string set, same relocation count, same area (shared callee family or non-empty same string set, and no differing known module), callee-set Jaccard >= 0.50 and constant-set Jaccard >= 0.50, with at least one shared callee or two shared constants; sorted smallest open body first, then smallest size gap

- open target candidates: 6945 (6945 analyzed)
- matched candidates: 35912 (35859 analyzed)
- pairs found: **0** (0 unique open targets, 0 unique matched neighbours)
- pairs with identical callee set: 0
- pairs with identical string set: 0
- pairs with identical relocation set: 0

Rank: smallest open body first, then smallest size gap.

| Rank | Open VA | Open B | Matched VA | Matched B | Gap | Same callees | Callee J | Const J | Same strings | Same relocs | Open state |
|---:|---|---:|---|---:|---:|---|---:|---:|---|---|---|
