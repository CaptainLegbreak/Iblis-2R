
## 2r-mkh0 (esk), 2026-12-24 01:08:25Z

# Complete CalculateKickDamage source port
Full primary CommonSkills4491..4575 and independently supplied complete modern refs/d2r93847/unpaired/14033AF30.cpp corroborate whole1247B. All nine external APIs identified ordinary gameplay (stat record/Total, item stats, MergeUnitStatLists, ItemRow, IsA, Inventory, Grid, LeftWeapon), kept opaque. Zero actual retail assertions in current native, unlike the older supplied caller's legacy unit assert; current nullptr early return retained. No protected/network/loader body inspection or inclusion.

Four launches: first1208B used flattened nullable ItemFlag; complete literal Items907 GetItemDataByType ->913 CheckItemFlagInline restores38B to1246/native1247. Modern supplied unsigned-short return boundary for Strength/Dexterity plus explicit signed-short caller conversion inert1246. Final normal log same1246. Exact Items1921/1938 default100/field!=1 behavior retained; ItemRecord116/118 and min/max10F/110 actual fields. Full Ratio source includes overflow branches and unsigned32 wrap products, no mathematical steering.

Not an isolated one-byte hit: frame60 matches, but kick spill24/native80, body-grid null arm structure, redundant C2 type compare, ratio constant lifetime/bonus roles and final min/max publication snapshots differ. Stock equiv.py refused: not same instructions,18 only ours/16 original. No EQUAL or equivalence claimed/filed. Original source return bool/mask semantics and ALL actual pointer/output interactions preserved. No fake homes, qualifier/barrier/extra uses/loop/call omission.
