
## 2r-8hy5 (claude), 2026-12-22 07:29:17Z

# 140686CC0 — reset an editor: empty text, clear context (and count), range from the span, clear the selection

Best: 303/323 vs 298 (/home/claude/scripts/686cc0.py; candidate.cpp in work/). Matches up to the selection reset:
sub_140682400(this, &{"" , 0}); optional n750 = 0; p580 = 0; both range ends = sub_1404C52A0(&copy of span 0x558, 0)
(span/owner fields as in the matched 140685D40).
The selection at 0x1248 is {float 0x00, flag 0x08, string 0x10 (Inner_1405A26B0)}; when the flag is set it is assigned
a value-initialised selection: the original zeroes the 0x38-byte temporary with movups (so the whole struct is
value-initialised before the string's default constructor runs), copies the float, does `if (flag) flag = false`
(the temporary's flag folded away), then sub_140088E90(&member.string, &tmp.string) and the temporary's string dtor.
Not reproduced: an aggregate gives piecewise stores and a live flag test; a private member (non-aggregate) gives the
zeroing but piecewise. Probably an optional-like member with its own operator=.
