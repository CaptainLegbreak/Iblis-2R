# 1402A3DC0

Original-image compatibility: mandatory guarded runner, original dump88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; missing/recovered pages excluded.

Shared ownership16B record array Reserve. Tagged capacity grows by half/current required, moves each object/control pointer pair and clears moved-from members, then destroys old range and frees owned storage. std::atomic<int> fetch_sub(acq_rel) models both actual LOCK XADD count words and virtual Destroy/Delete on final references. Allocator uses labelled physical Allocate slot and canonical accessor/Free ABI.

Two scratches: initial383B repeatedly read control after virtual destruction. Snapshotting the actual control pointer once in Ref destructor is required shared ownership lifetime behavior and restores native cached RDI; ordinary Move range boundary separates construction and destruction. Final363B and7 unwind entries (both chained records included) EQUAL. No qualifiers, barriers, padding, flags, fake uses, or extra fields. Inlined helper bodies are not independently compared.
