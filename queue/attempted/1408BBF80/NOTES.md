
## 2r-l9k4 (claude), 2026-12-16 10:08:25

# 0x1408BBF80 — erase(remove_if(...)) over 16-byte callback entries

candidate.cpp is a 7-byte miss: everything matches except the register that holds
the callback address 0x1408BC020 (ours `lea r8`, the image `lea rcx`, hoisted above
the first begin==end test). Structure that got there: separate inline FindIf /
RemoveIf (STL shape: `while (++next != last)`) / Erase(first,last) helpers, memmove
declared with its 0x1415714E0 marker.

Tried without effect: reversed compare, `!pContext`, predicate struct by value and by
reference with captured fn/context, local order of begin/end, two-step erase,
`std:c++17`, while-form find. A single fused function (no helpers) or a predicate taken
by value grows the body (163/206 B) because the not-found path gets its own return.
Next idea: a real lambda/std::function-style predicate or the vector as a class with
member erase(), which may change register preference.
Twin of 0x1408B8740 (same body, callback 0x1408BC020); same 7-byte miss. Also tried a vector class with member Erase(): 154 B.
