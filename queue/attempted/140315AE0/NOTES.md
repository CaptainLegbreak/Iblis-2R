
## 2r-cl1 (claude), 2026-12-11 18:20:10

1.14d body is the right shape, but D2R inlines many callees across files (MERCS create, pet info, stat get/set, hireling records) and the codex_convert draft (1269 lines) stops on ITEMMODE_RecalcEquippedI... not being declared. Start by fixing the draft's compile errors, then compare call by call.

## 2r-8hy5 (claude), 2026-12-14 16:30:07

Not worked in depth. Large 1.14d-paired loader (140315AE0) whose body needs the D2R x64 layout of sgtDataTables and several cross-file inlined callees; codex_convert draft does not compile (undeclared D2ExperienceDataTbl and others) and its table offsets are 1.14d predictions. No DATATBLS loader is matched yet, so the shared data-table layout is the first job before any of these.
