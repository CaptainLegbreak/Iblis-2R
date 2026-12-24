# Actual StatsEx GetTotalStatValue boundary: EQUAL136B

Positive ordinary gameplay identity from complete Codex D2Common/Stats/StatsEx.cpp781 UnitGetItemStatOrSkillStatValue and actual GetTotalStatValue body727. Exact LowQuality callers confirm pointer/stat/layer role. Known opaque ordinary dependencies F94C0 item-stat-cost record and250F10 totalstat lookup; no callee body work needed.

Fresh-owner mechanism: preserve actual inline GetTotalStatValue(version,stats,stat,layer) boundary instead of old flattened manual wrapper. Version read appears in the wrapper argument, while real nullable-stats and record checks stay inside helper. First source probe136byte/unwind EQUAL but canonical source types inconsistent. Adopted exact F94C0 Record_1400DD5D0* declaration and canonical F10 StatRecord* declaration, with labelled non-original opaque pointer-view conversion of same physical record. Fresh owned logged EQUAL136B+4unwind, one standard LTCG empty-message setup removed by unchanged stock matcher.

Prior supposed PGO layout gate was actual source shape: this real helper naturally places sharedreturn0 after stats test and MOVR8 before record test. No qualifiers/barriers/flags/padding/profile/normalizer alterations. Official pinned image and stock tools only.
