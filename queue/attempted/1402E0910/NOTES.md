
## 2r-lanes0709-esk (esk), 2026-12-16 17:27:16

Saving old head before allocator call reproduces rbx lifetime. Original source baseline was 140 B, corrected old-head version150 B (143 B after LTCG), but29 bytes differ around +0x46 due state store/restore scheduling. C++17 unchanged. Placement construction adds a null branch and is worse; rejected. Two honest member-store orders remain28 B different. No exact hit.
