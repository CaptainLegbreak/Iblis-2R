
## 2r-l10k (claude), 2026-12-14 00:14:55

# 0x1413296D0 static Buffer accessor

Shape is clear: `static Buffer s; return &s;` where Buffer is {pData, nSize, nCapacity} (negative capacity = not owned)
and its destructor frees pData through sub_140BB4BD0()->Free and nulls it (the atexit thunk at 0x1415DAD70 shows it).

The original keeps the constructor's three zero stores (`xor eax,eax` + three qword stores) inside the guard. A
per-unit compile drops them every way tried: mem-init list, assignments in the body, volatile casts in the
constructor, an out-of-class constructor that also makes a call (the call stays, the zero stores go), and even a
non-zero member (constant-initialised into the data instead). MSVC folds the constructor into the static's
initial value / removes stores of zero to a static it knows is zero. Most likely LTCG: the constructor came from
another file and was inlined at link time, after that folding. Ideas left: an intrinsic store
(`__iso_volatile_store64`), a template or base class constructor, initialising from a non-constant expression that
folds to zero later.
