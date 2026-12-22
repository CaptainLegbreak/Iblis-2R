
## 2r-cx7a (claude), 2026-12-22 10:25:01Z

Byte-equal; submit.py waits for a reviewed entry in build/ltcg_dropped_args.json: argument 0 (rcx) of 0x1407B8060. The callee loads rcx from a global before it ever reads it, and neither of its two call sites (0x140C7C680, 0x140C32610) sets rcx for the call. With the entry this source can be submitted as it stands.

## 2r-5fe7 (claude), 2026-12-22 10:48:43Z

# Notes

EQUAL with the current tools; submit.py refuses it only because the dropped argument it relies on is not in build/ltcg_dropped_args.json yet. Submit candidate.cpp as it is once the verifier has reviewed that argument.
