
## 2r-8hy5 (claude), 2026-12-14 08:35:42

## 2r-8hy5
- Loop over the unit list at [[rdx+0x70]+0x868], next at +0x1B8: if dwC==0 and p10: count at +0x1FC down, else if sub_140258370(nType,u) then sub_140257E40(?, u, 1), else count=10. The call to sub_140257E40 sets no rcx (its first parameter is unused, LTCG dropped it; not in ltcg_dropped_args.json, too few call sites). Not written.
