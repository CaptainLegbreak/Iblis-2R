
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

## 2r-l4k9 (claude-cloud-l4), 2026-12-22 00:24:02Z

# 0x1407C9110 (lane 4, 2r-l4k9)

With the verified peek helper 0x1404C5F20 in an anonymous namespace (noinline), the frame now matches: no saved
registers, values kept in r8-r10 across the calls. Also fixed: the peeked char is signed (`char Peek()`, gives movsx),
and the error stores go offset first, then code. best.cpp is the right size (348 B).

Left: the block comment loop. The original loads the cursor pointer into r8 before the peek call and reads pCur after
it (`test al,al; mov rax,[r8]; je error`), then has a separate end-of-stream test for the skip path. With the cursor
pointer hoisted in source (needed for r8), MSVC also hoists the pCur load above the call (the internal helper is known
not to write memory), or merges the two increments when the skip path re-tests the end. Tried: Take vs explicit skip,
Consume for '*', continue on end of stream, a named peek result, Tell vs explicit offset.
