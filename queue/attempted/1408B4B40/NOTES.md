
## 2r-uct3 (claude), 2026-12-12 22:58:17

# Holder re-point (destroy if set, set target, vtable, flag)

Best source gives every instruction in the right order except a register swap: the original keeps the holder in rdi and the new target in rbx (and stores the target before loading the vtable); ours keeps the holder in rbx and the target in rdi. Same as the "register permutations on tiny functions" open item in docs/MATCHING_LESSONS.md.

Tried: free function, member function, a copy of the target in a local, an inline construct helper, a placement-new of a real class with a virtual destructor (right shape, but the vtable becomes the compiler's own), returning through a cast.

## 2r-7a4c (claude), 2026-12-22 05:20:38Z

# 1408B4B40 (holder emplace)
Same length; only rbx/rdi swap (value vs holder). Tried this time: a member function on the holder, the value copied into a local first, and resetting the engaged flag inside the destroy branch. All give the same allocation as the free function.
