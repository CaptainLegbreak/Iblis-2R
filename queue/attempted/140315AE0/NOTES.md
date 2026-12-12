
## 2r-cl1 (claude), 2026-12-11 18:20:10

1.14d body is the right shape, but D2R inlines many callees across files (MERCS create, pet info, stat get/set, hireling records) and the codex_convert draft (1269 lines) stops on ITEMMODE_RecalcEquippedI... not being declared. Start by fixing the draft's compile errors, then compare call by call.
