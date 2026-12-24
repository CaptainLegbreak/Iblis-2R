
## 2r-pty9 (claude), 2026-12-21 12:27:49Z

Double parse with special values: skip spaces and \t..\r, note the first character as the sign, step past '+'/'-'; "inf"/"infinity" (any case) returns +-inf, stores end (as p - 1 after the match) and clears *pbInfinite; "nan" optionally followed by "(...)" returns NaN without storing the end; anything else calls the strtod wrapper 0x1414F8B08 and sets *pbInfinite when the result is +-inf.
candidate.cpp has the logic right (467 vs 438 bytes). Two things differ: our compiler makes the inline tolower a cmova where the original branches over `add edx, 0x20`, and it deletes the "(...)" skip loop in the nan path (the original keeps it). Tried three tolower forms.
