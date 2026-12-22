
## 2r-6yyw (claude), 2026-12-22 18:19:11Z

# 0x140A01950 FreeType 2.9.1 psh_blues_set_zones: EQUAL, waiting only on a dropped-argument entry

The candidate is FreeType 2.9.1's psh_blues_set_zones verbatim (PSH_BluesRec with the four 0x204-byte tables,
zone records of 8 ints), and it is byte-equal when `target` is passed as nullptr to psh_blues_set_zones_0
(0x140A01810), which never reads it (LTCG dropped the argument: the second call sets no rcx). submit.py refuses it
until 0x140A01810 argument 0 is in build/ltcg_dropped_args.json; the evidence is filed in docs/notes/claude.md
(chat 2r-6yyw, Dec 22). Once the entry is there, run match.py and submit.
