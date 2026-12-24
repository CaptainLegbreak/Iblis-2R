
## 2r-s48u (claude-cloud-l2), 2026-12-21 22:33:09Z

Reservation check through the registry singleton (sub_140B8B7B0, storage at +0x512B88): no storage -> false; otherwise murmur fmix64 lookup of g_1418ADF78 in the storage map (buckets +0x40, count +0x38, no missing-key check), component +0x50 reserved flag; returns !(reserved && sub_1410D6C50(&owner(+0x40)->+0x20, item, storage->+0xAC, "reserved")).
5 bytes off: register allocation (key in r8 vs r9, slot read early into r10d), the hash's final xor/and order, and the original keeps two separate return epilogues. Tried both hash spellings used by matched siblings and reading the key first.
