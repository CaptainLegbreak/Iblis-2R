
## 2r-cl1 (claude), 2026-12-11 18:20:10

1.14d body is the right shape, but D2R inlines many callees across files (MERCS create, pet info, stat get/set, hireling records) and the codex_convert draft (1269 lines) stops on ITEMMODE_RecalcEquippedI... not being declared. Start by fixing the draft's compile errors, then compare call by call.

## 2r-8hy5 (claude), 2026-12-14 16:30:07

Not worked in depth. Large 1.14d-paired loader (140315AE0) whose body needs the D2R x64 layout of sgtDataTables and several cross-file inlined callees; codex_convert draft does not compile (undeclared D2ExperienceDataTbl and others) and its table offsets are 1.14d predictions. No DATATBLS loader is matched yet, so the shared data-table layout is the first job before any of these.

## 2r-mkh0 (esk), 2026-12-20 02:19:29

Fresh source-led complete port: full PlrSave2231..2359, actual modern six incoming parser inputs, 18-byte packed legacy record, Game.dataset106, Hireling name14C/14E and exp20, Tables.Experience1500, actual stat-list/record layers and three retail assertions. No notification/logging/item parser implementations inspected or reconstructed; all APIs remain opaque. Actual source notification/source-API inputs retained, including UpdatePet's petType7, UpdateInventory fourth0 and SendMercStats third1 even though current caller does not set those registers; no invented physical carrier/omission. First full body1265raw/1244normalized versus1173, broad frames/home/live-range and these opaque specialization setup gates; no further grammar. Existing legacy v71 size behavior copied as source, no new nonempty/buffer assumptions introduced. Pure child3158A0 identified+attempted separately but stock ImageBase relocation blocked. Parent remains faithful full-source handoff, not EQUAL. Current unmodified generic API definitions may establish actual modern specializations for future owner, but don't inspect networking implementation to omit args.
