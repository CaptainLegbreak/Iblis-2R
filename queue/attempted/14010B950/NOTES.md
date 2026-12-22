
## 2r-c104 (claude), 2026-12-22 23:20:42Z

Equal in every byte but one instruction: 0x14010CF60's argument 1 is now in build/ltcg_dropped_args.json, but its setup here is `movabs rdx, <key>` and tools/ltcg.py's SETUP list has no 'movabs', so it is not removed. With that word added the kept source should match as it stands. That is a change to the judge: owner's decision.
