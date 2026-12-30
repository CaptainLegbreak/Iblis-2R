
## 2r-l38k (claude), 2026-12-30 15:55:27Z

2r-l38k, 2026-12-30: everything is equal once the body of 0x140AA0BC0 (243 bytes, attempted) is in the unit as `static __declspec(noinline)`: the view it takes by value then shares its stack slot with the
views of the two cases, as in the original (0x110 frame; without the body it's 0x120). So this one falls with 0x140AA0BC0. In the candidate a simplified stand-in body takes its place. The path's destructor is
noexcept(false) and it's built by a constructor that calls 0x140AA0BC0 (state 0 starts right after the call).
0x140AA0BC0 itself: it takes no base (the seed is the constant (long long)(int)0x80000000 and 0x140AA0430 has three arguments). docs/handoff/lane38b/140AA0BC0.near.cpp is 2 bytes off: ours sends the `c == 0` exit of
the drive-letter check past the hash loop with a copy of the loop's preparation, the original lets it test `al` again. The empty string's stores come out right with `nSize = 0; pData = aInline; pData[0] = 0; nCapacity = ...`.
About 700 forms of the check and of the hash (bool helper, root length, goto-free nesting, class with the prime as a member, empty loops at every place) keep the copy.
