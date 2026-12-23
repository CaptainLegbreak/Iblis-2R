
## 2r-8osc (claude), 2026-12-23 02:39:56Z

Chat 2r-8osc. static map from the armour weights' names to 0..3, built from an initializer list with everything inlined; 0x1404E1FB0's rcx is not set by either call here
(both are in this function; the callee overwrites rcx before reading it; already in ltcg_proved_args.json): it needs argument 0 in build/ltcg_dropped_args.json.
Best source: the bucket count in a local that is read again only after the calls that change it (that gives the original's rsi), the key as a view filled size first,
the search as if (pNode) do..while. Tried for the two spots: IsEmpty(), integer and union reads of ppBuckets, five forms of the comparison, late-folded stores
between test and use, the hash 0x140064860 with its helper in the unit, noalias, asmclimb (1208), walk (960).
