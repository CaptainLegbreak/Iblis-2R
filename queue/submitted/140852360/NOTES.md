# 0x140852360: hash map rehash-on-load wrapper (twin of verified 0x1405EAF20)
Only difference: the image never sets rcx before calling 0x1408523E0 (its map argument, always 0 here), so it needs a dropped-args entry 0x1408523E0 arg 0, which neither build/ltcg_dropped_args.json nor ltcg_proved_args.json has. Otherwise EQUAL.
