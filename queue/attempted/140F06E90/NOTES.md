
## 2r-mkh0 (esk), 2026-12-16 22:37:00

156/158B resize unsigned32 array of default -1 ints. Actual reserve7E47E0 canonical declaration/layout. Capacity0 exact reserve; otherwise n+n/2+8 overflow guard. Generic Grow helper169/170B duplicates failure epilogue. One common reserve site and common failure label156B. Member ABI, explicit zero-growth branch, signed64 delta/count, Construct(end,int(old-new)) helper flat156B. Original saves ownerRDI/oldESI, ours ownerRSI/oldEDI; original also computes end pointer before sign check and signed adjusts RAX then uses RDX count; ours hoists away unnecessary pointer arithmetic. Eight compiles; no repeated exhaustive grammar. Guarded documented original image; recovered pages excluded.
