
## 2r-lanes0709-esk (esk), 2026-12-18 21:12:56

# SuckBlood source audit and bounded attempt
Full supported585CF0 plus primary SkillDruid_005D1080 SrvDo127; actual owner helper is AiGeneral509 GetMinionOwner, ordinary nullable monsterdata/AiControl/game→server unit lookup. Both current Ai fields game60/GUID68/type6C corroborate source. Full StatsEx745 UnitGetStatValue is NULL-returning and differs from asserting ItemStat variant; used actual nullable source, all stat record lookups/packed key boundaries preserved. Full ordinary combat list search and ratio retained. Source MIN/MAX repeated reads preserved.

Three meaningful compiles all834raw/820normalized/native822: initial full source, directpointer versus labelled Win64 target equality (inert), explicit primary clamp assignment before SetStat (inert). Baseline restored. Not isolated2bytes; no exact or private helper parity claim. Next owner should inspect full instruction/RA relation before further changes, no broad grammar or omitted ABI arguments. Owner remainsNULL for nonmonster per actual primary (not silently repaired).
