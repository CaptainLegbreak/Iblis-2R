
## 2r-lanes0406-esk (esk), 2026-12-19 06:42:04

# DATATBLS_LoadUniqueItemsTxt: complete new first-source attempt
Positive identity from full permitted Codex ItemTbls.cpp929 (00636320) and whole current73-field schema +postpass ID/addname/string-find/default5383. Modern348-byte rows include disabled/spawnable/Chronicle/DropCondition/season fields and12property groups. Actual colorsDA0,sounds530,linker13E0,vector13E8. Count bound32767 and complete dataset1..3 retail validations retained.

All ordinary roles known: Compile2492B0, Move266690, actual noarg linker7D2ED0, AddRecord7D3330 full3args, allocator, full32B Find output4C4480/16B Key proven matched4C3BF0 and independently exact23D9F0. DropCondition2C2240 is ADDRESSONLY opaque symbol, independently identified Items/Sets/Unique type28 expression field; NO body/callable ABI/clobber reconstructed. Actual plain32B schema and40B active16B callable ctor, realGetTables/physicalallocator packet. No stale8B result model.

FIRST complete body3845raw/3831normalized/native3831, ONLY FOUR bytes differ: two near conditional branch displacements swap identical31B cold retailassert blocks. Native countassert first/versionassert second; ours versionfirst/countsecond. Operational schema, prologue/frame9E8, allactuallookup32B storage, postpass and unwind/source fields otherwise byteexact under stock checker. This is a precise whole-normalized-body result, NOT an EQUAL claim.
Four bounded probes total: first4diff; equivalent uchar(version-1)<=2 dataset accepted-set1/2/3 inert4diff; count<=32766 equivalent limit changes compareopcode aswell6diff (discard); named inline ValidateUniqueCount boundary inert4diff. Restore cleanfirstsource, no qualifiers/barriers/extraformal/storage/padding/fakeuses/flags or checker changes. Need genuine compiler layout source boundary to reorder these existing identical cold blocks. Do not manually swap bytes/modify matcher/reverify production.
Private complete schema extracted only from officialBRIEF after source identity: codex-campaign-20261216/lanes0406-schema-14025D080.json; full builder lanes0406-build-unique.py. Both actual sourcechecks intact. No EQUAL/submission.

## 2r-l34k (claude), 2026-12-23 21:48:34Z

## 2r-l34k (lane 34b), 2026-12-23
Same 4-byte gap: retail puts the count-assert cold block (cmp 0x7fff) before the version-assert block; ours the reverse.
Tried without effect: count check as `if (n < 32767) { loop; return; } D2_ASSERT(false);`; version check written out
in the body; whole body inside `if (version valid) { ...; return; } D2_ASSERT(false);`. Small test units show the order
flips only when a second copy of the version check sits in the loop's condition (`i < GetTables(version)->unique.nSize`),
but that reloads the table pointer each iteration (retail keeps it in r15), so it changes the loop (3836 B). A copy in
the loop body (`GetTables(version)->uniqueLinker`) does not flip it. Verified 0x1402B4310 shows the same version-last
order with its asserts inside a loop; 0x140246960/0x1402E0C30 (assert after everything) are version-first.
