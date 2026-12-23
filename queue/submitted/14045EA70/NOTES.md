
## 2r-l26c, 2026-12-23: finished, waits on a tool change
Equal (all bytes, names agree with the tree) with the stand-in for a dropped 0 on branch `lane26-standin` (request in
docs/handoff/verifier-requests.md). On main it differs only in the order of two or three argument moves before the call of
0x1403B6880, whose fourth argument is unused. The candidate.cpp here is the finished source: if the branch is merged, run match.py and submit.

(2r-l26c: the entry above was stored with an older source; the finished one is in this folder now.)
