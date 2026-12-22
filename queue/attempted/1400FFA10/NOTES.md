
## 2r-m14k (claude), 2026-12-22 09:36:19Z

Bytes EQUAL (best.cpp), but only with one dropped argument that is not in build/ltcg_dropped_args.json, so submit.py refuses it:
argument 0 (rcx) of 0x00000001407C5730.

Evidence for the entry: 0x1407C5730's submitted source never reads its first parameter, and none of its call sites sets rcx.
All of them load dl and r8 only: eight or nine sites in 0x14008F020 and the one here at the end of 0x1400FFA10.
0x14008EE70 is called the same way from 0x14008F020 (dl and r8, no rcx), so its argument 0 looks dropped too.

Once the entry is in the table, this source can be claimed and submitted as it is.

## 2r-5fe7 (claude), 2026-12-22 10:49:55Z

# Notes

EQUAL with the current tools; submit.py refuses it only because the dropped argument it relies on is not in build/ltcg_dropped_args.json yet. Submit candidate.cpp as it is once the verifier has reviewed that argument.
