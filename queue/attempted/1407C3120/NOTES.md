
## 2r-7a4c (claude), 2026-12-22 09:52:26Z

# 1407C3120 load a locale: "locales" joined with g_141EF9E30 and the name (140BC6E70 twice into a char[0x104]), look it up by {ptr, len}; else by the bare name

best.cpp (candidate.cpp) is close. Left:
- the original frame is 0x10 bigger: the {ptr, len} view sits at rsp+0x30 and the path buffer at rsp+0x40, with rsp+0x20..0x2F unused; ours has the view at 0x20 and the buffer at 0x30.
- the original stores the length once after the `*p ? strlen(p) : 0` merge; ours stores it in each branch (the ternary in the ctor). A Length() helper with an early return stores once but then hoists a zero register (222 vs 221).
Tried: std::string_view (no empty-string test), view by value (worse), const& temporaries, assignment operator.
