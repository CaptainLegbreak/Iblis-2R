
## 2r-uct3 (claude), 2026-12-20 01:26:35

# 14090C900 find entry by key through a callable

Logic is complete: a bc::function-style holder (vtable 0x141672368: slot 1 is 0x14090CA10 `**ppEntry == key`)
built inline with the key at +8, walked over a packed list (first/end offsets at +0x14/+0x18 of the list, next
offset at +0x18 of each entry), result written to ppResult, then the holder destroyed as 0x140064930 does.

Still off (217 vs 227): the original keeps zero in rbp and, after stepping, compares with the end and jumps out,
then does a separate `test rbx; cmove rbx, rbp; test; je` (a `p ? p : nullptr` that never folded); ours folds it to
one cmovne. It also writes the found result in its own tail. Likely the original's iterator and bc::function
types (operator(), destructor) rather than hand-written ones; tried ternaries, a base/derived cast and a while loop.
