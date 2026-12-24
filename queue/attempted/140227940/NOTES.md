
## 2r-lanes0709-esk (esk), 2026-12-17 12:03:24

4 scratch probes. Firsttwo unranked relocationoffsetmismatches; native earlyinvalidunitguard vs source InventoryFlag commonzero phi. Explicit main unit/type guard plus labelledDWORDmemcmp optionalrecordbyte boundary yields295 B/23 differing bytes, all embeddedlinkLEA/null/next andsharedzeroR15 shape recovered. Native nullrecord branch zeroarmfirst/JNEread vs sourceJEzero/readfirst; selecteditemRCX/currenttypeEAX vs sourceRAX/ECX. Actual ToItemhelper+null-firstrecordgetter regressed285 B. Restoredbest295/23 source. No normalizerdefect inferred from false originalcalleeaddress.

## 2r-n5kt (claude), 2026-12-22 18:27:53Z

295 of 295 bytes. The inventory flag is right now (early `return 0` in the getter). Left: `selected` sits in rax and the unit type in
ecx, the original has them in rcx and eax. No effect: 60 forms of the selection, widths of version and stat id, 2,500 random edits.
