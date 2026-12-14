
## 2r-8hy5 (claude), 2026-12-14 10:03:43

# 0x140411ED0 (quest 13 trigger, then sub_14027F320(unit, state))

Logic and block order match. Two differences remain (126 vs 131 bytes): the original tests the found quest pointer again after the search loop exits (a redundant null check), and keeps the event pointer itself in r8 where ours keeps &event->unit. Tried an inline find helper with return, a break-then-return helper, and the goto shape used by 0x14038F290. None keeps the redundant test; likely a PGO/LTCG artefact.
