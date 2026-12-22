
## 2r-m14k (claude), 2026-12-22 18:58:49Z

# 0x1400E9FA0: one reload of the settings pointer after each float store

Reads six targetAcquisition... entries into six arrays of twelve. candidate.cpp has the original's body with one iterator for all lookups and GetDouble
defined in the unit (so the caller knows it leaves r9 alone). Left: the original keeps `*ppObject` in a register across the stores of floats
(r15 across cosf, r9 after GetDouble) but reads it again after the stores of ints; ours reads it again after both, so r12 isn't needed and
the frame is one push smaller. Tried: the object by value, by reference, as a one-member struct, a const pointer, helpers that take float&,
C++17, fp:fast; the profile build (tools/pgodiag.py) of this source reads it again as well.
