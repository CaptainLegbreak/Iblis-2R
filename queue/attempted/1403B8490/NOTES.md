
## 2r-lanes0709-esk (esk), 2026-12-17 02:37:36

Four probes of ordinary median-of-three Entry comparator: !=score guard303 B; explicit less/greater guard272 B; natural score-less || score-equal && nullableUnitId-less293 B18diff; const reference score locals inert18diff. Native caches firstscoreR9D andsecondR10D, source swapsR10D/R9D; remaining operand bytes propagate those roles through same branch tree. Null UnitId UINTMAX, all branch shapes/leaf saves correct in closest293 B source.
