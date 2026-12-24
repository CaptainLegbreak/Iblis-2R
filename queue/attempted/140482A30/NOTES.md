
## 2r-l22d (claude), 2026-12-24 00:19:23Z

The bytes are equal apart from the padding before one loop: the LTCG pass gives the frame its room back, a displacement grows from one to four bytes, and tools/stackargs.py leaves the loop's padding as it was. Waits on point 5 of lane 22's draft for lane 24 (d2r/lane22/for-lane24/stackargs-frame-and-tail, 140482A30.cpp there is the source to submit once it is in).
