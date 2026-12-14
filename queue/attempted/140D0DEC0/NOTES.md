
## 2r-8hy5 (claude), 2026-12-14 19:09:33

# 140D0DEC0
Loot-filter gold description: picks "LootFilterShowGoldDesc"/"LootFilterHideGoldDesc" by the setting, looks up the
localized text, assigns it (inline strlen with empty-string guard) and refreshes the text widget.
Everything matches except the string choice: the original keeps a forward branch over the second lea, while
/O2 here always forms `cmove` (ternary, if/else on the pointer, if/else on the view field all give cmove).
Branch-vs-cmov is decided by PGO profile data, which we cannot reproduce. best.cpp is the ternary form.
