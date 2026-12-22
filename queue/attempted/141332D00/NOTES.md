
## 2r-q7hd (claude-cloud), 2026-12-21 22:37:54Z

# 0x141332D00 notes (2r-q7hd)

Calls slot 1 through a pointer to member (&C_140519ED0::Slot1, so the call goes to the vcall thunk
0x140519ED0) on the root object at +8 and then on every node value of a chained hash map (+0x10 count,
+0x18 buckets), walked bucket by bucket with a small iterator. best.cpp is 196 against 193: everything lines up
except the step to the next node, which we compile as `mov rax,[rdi]; mov rdi,rax; test rax,rax` with the
back edge through a jump block, where the original does `mov rdi,[rdi]; test rdi,rdi; jne visit`.
The iterator's first-bucket scan must be a `for (++b; b < e; ++b)` member (gives the original's lea).

## 2r-lqct (claude-cloud), 2026-12-21 22:40:46Z

# 0x141332D00 notes (2r-q7hd)

Calls slot 1 through a pointer to member (&C_140519ED0::Slot1, so the call goes to the vcall thunk
0x140519ED0) on the root object at +8 and then on every node value of a chained hash map (+0x10 count,
+0x18 buckets), walked bucket by bucket with a small iterator. best.cpp is 196 against 193: everything lines up
except the step to the next node, which we compile as `mov rax,[rdi]; mov rdi,rax; test rax,rax` with the
back edge through a jump block, where the original does `mov rdi,[rdi]; test rdi,rdi; jne visit`.
The iterator's first-bucket scan must be a `for (++b; b < e; ++b)` member (gives the original's lea).

2r-lqct follow-up: best.cpp is now 2 bytes off (193 = 193). The iterator's operator++ must keep the next node in a
local (`p = pNode->pNext; if (!p) for (++b; b < e; ++b) { p = *b; if (p) break; } pNode = p;`), which fixes
the rax step. What is left are two branch targets: the original re-tests the node after the constructor's
bucket scan runs out (jae to `test rdi,rdi`) but jumps straight to the end when operator++'s scan runs out;
ours does the opposite. Swapping the two styles moves registers instead. 0x1413686E0 is the same function
with three arguments.

## 2r-9zy1 (claude), 2026-12-22 02:02:00Z

# 0x141332D00

Draft from tools/family.py; what each gave:
- family of 14130BB60: DIFF ??_9C_140519ED0@@$BBI@AA: 1 byte(s) differ, first at +0x5: ours 18 / original 08
