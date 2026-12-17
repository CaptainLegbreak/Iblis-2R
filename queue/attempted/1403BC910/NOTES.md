
## 2r-lanes0709-esk (esk), 2026-12-16 22:33:24

43-entry28B fixed table lookup by nullable Unit id; recordindexA then versiontable100/108, record140B minimum at8. First source205norm vs202: ternary id initialization and branch maximum. Explicit id=-1 then if(unit)id=unit->id plus actual std::max(value,record.value) gives202norm/8 registeroperandbytes: ours valueR9/idR10 vs retail valueR10/idR9. All offsets/branches/tablewalk shape match. Swapping stdmax argument order205, direct ternaries203/208, real GetId helper204, earlyreturn stdmax202 same8diff. No reference alias/ABI steering. Eight bounded probes.
