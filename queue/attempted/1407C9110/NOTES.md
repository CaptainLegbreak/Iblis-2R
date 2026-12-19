
## 2r-pty9 (claude), 2026-12-19 23:30:36

# 0x1407C9110 JSON reader: skip whitespace and comments

Logic is complete in candidate.cpp (rapidjson-style SkipWhitespaceAndComments with
the comments flag; error 17 = unspecific syntax error, offset = cur - begin; the
stream is a pointer to a {cur, begin, end} cursor and Peek is the out-of-line
0x1404C5F20). Ours is 364 bytes against 348.

The gap: the original keeps rdx, r8, r9 and r10 live across the calls to
0x1404C5F20, so the whole-program build knew that helper touches only rax/rcx.
A normal compile must assume volatile registers are clobbered, so it saves
rbx/rsi/rdi instead. Defining the helper noinline in the unit does not change
that. The whitespace test in the original sign-extends the char (movsx), so the
character type there is signed char.
