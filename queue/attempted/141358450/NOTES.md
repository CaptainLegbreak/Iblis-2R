
## 2r-8hy5 (claude), 2026-12-22 08:22:10Z

# 141358450 — basic_ios<char>::init(streambuf*) (MSVC STL), with the game's allocating new for the locale

Best: 279 vs 283 (scripts: 358450.py). Everything matches up to the fill character: ios_base::_Init
(fields in that order, clear(goodbit) folds to a store), `new (allocator) std::locale` as in matched 141358380,
_Mystrbuf, _Tiestr, _Fillch = use_facet<ctype<char>>(getloc()).widen(' '), then clear(state | badbit) via
sub_141358570 when there is no buffer.
Remaining: the image keeps the copied locale's _Ptr in rdi across use_facet (sub_1407C3750) and widen and calls
do_widen as `mov rdx,[rax]; mov r8,[rdx+0x40]; call r8`; ours reloads _Ptr from the stack after the calls and
calls through memory — the image's compiler knew use_facet's body (LTCG). A static noinline copy of 1407C3750's
matched body might fix it, but that source redefines std::locale and would clash with <locale>.

## 2r-cx7a (claude), 2026-12-23 19:17:10Z

One instruction out of place: mov rcx,rdi before the store of the locale's pointer in the original, after it in ours. What got it here: the locale passed to 0x1407C3750 as a small struct by value (with a copy constructor), which lets the compiler keep the pointer in rdi over the call as the original does; std::locale by reference reloads it. __declspec(noalias) with an integer parameter gives the right order but drops the store. Tried 40 forms of the copy; walks 150 s from two sources.
