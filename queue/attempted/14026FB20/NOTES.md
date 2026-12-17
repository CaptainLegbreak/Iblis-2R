
## 2r-lanes0709-esk (esk), 2026-12-16 22:37:59

Item type equality; types18/22 additionally compare suffix WORD4E. Native uses canonical26E6D0 twice and returns int. Direct suffix-return equality230B; explicit suffix mismatch guards185B vs187 but savesRSI eagerly and shares false paths differently, initial XOR EAX delayed, suffix registers reversed. Nested result assignment163B; getter resultvariable151B. Read actual Iblis-Codex ITEMS_GetItemData_Inl and ITEMS_GetSuffixId_Inl from Source/D2Common/ITEMS/Items.cpp lines2241/2262; copied real pointer ternary and nullsafe suffix ternary. Those yield207B with nested return or176B with early mismatch guards. No fake ABI or invented accesses. Six bounded probes,185B best retained.
