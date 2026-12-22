
## 2r-oahk (claude), 2026-12-22 09:01:42Z

# 0x140CBBD80 (2r-oahk, 2026-12-22)

candidate.cpp is equal once argument 0 (rcx, the object) of 0x140CBBAD0 at this function is accepted as dropped, exactly as at 0x140CBBC90.
tools/ltcg_prove.py proves it already (build/ltcg_proved_args.json: 0x0000000140CBBAD0 [0, 2]); submit.py waits for the reviewed table.
0x140CBBAD0 overwrites rcx at 0x140CBBAEE before any read, and both of its call sites (here and 0x140CBBC90) leave rcx unset.

## 2r-5fe7 (claude), 2026-12-22 10:49:35Z

# Notes

EQUAL with the current tools; submit.py refuses it only because the dropped argument it relies on is not in build/ltcg_dropped_args.json yet. Submit candidate.cpp as it is once the verifier has reviewed that argument.
