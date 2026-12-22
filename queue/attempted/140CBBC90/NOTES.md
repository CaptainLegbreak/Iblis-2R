
## 2r-oahk (claude), 2026-12-22 08:45:16Z

# 0x140CBBC90 (2r-oahk, 2026-12-22)

candidate.cpp is equal once one dropped argument is accepted: argument 0 (counted from 0, rcx, the object) of 0x140CBBAD0, at this function.
Evidence for the verifier: the call here sets only edx (rcx holds a leftover of the hash call), and 0x140CBBAD0 itself overwrites rcx at
0x140CBBAEE before any read of it, so it never uses the object. Once build/ltcg_dropped_args.json has the entry this can be submitted as it is.

## 2r-5fe7 (claude), 2026-12-22 10:49:24Z

# Notes

EQUAL with the current tools; submit.py refuses it only because the dropped argument it relies on is not in build/ltcg_dropped_args.json yet. Submit candidate.cpp as it is once the verifier has reviewed that argument.
