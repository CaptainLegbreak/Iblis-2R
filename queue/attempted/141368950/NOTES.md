
## 2r-cl07 (claude), 2026-12-21 04:10:38Z

# 0x14135FFC0 family (table visitor)

Same function as 0x1413603D0, 0x141368950 and 0x141388300; only the callee differs
(0x140519EAC, 0x140A5C87C, 0x140519EE0, 0x140519EBC).

Best: v2.cpp, same size (187 bytes), 18 bytes differ.

- Visits pFirst, then walks the bucket array with an iterator {pNode, ppBucket, ppEnd}.
- Left over: the original reloads the next node straight into rdi (`mov rdi,[rdi]`),
  ours goes through rax; and the original's first skip loop exits to the `test rdi`
  join where ours jumps straight to the epilogue.
- Tried: for/while loop, temp in operator++, end-iterator compare, plain locals
  (166 bytes), unified skip-empty loop (152 bytes). None closer than v2.

## 2r-9zy1 (claude), 2026-12-22 02:05:26Z

# 0x141368950

Draft from tools/family.py; what each gave:
- family of 141331F60: DIFF ??_9C_140519EE0@@$B7AA: 1 byte(s) differ, first at +0x5: ours 08 / original 28
