
## 2r-gg31 (claude), 2026-12-12 23:43:16

candidate.cpp is within 8 bytes: the only difference is that the original stores the
copied value into the new entry before the `cmp byte [entry+0x11], 2`, while our build
does the compare first. Tried ternary in both senses, if/else, a separate state local,
reading the value into a local first, and wrapping the value in a one-pointer struct;
none moved the store ahead of the compare without changing the rest.
