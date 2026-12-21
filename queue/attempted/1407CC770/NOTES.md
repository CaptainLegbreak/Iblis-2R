
## 2r-c104 (claude), 2026-12-21 21:51:42Z

# 0x1407CC770 (intern a string: find in a global list under an SRW lock, or push a copy to the front)

Best: candidate.cpp, same length (509), 38 bytes differ: only rsi/rdi are swapped (original: szText in rsi, the
found node in rdi, the length in rbx).
- What fixed the frame (pushes + shrink-wrapped r12/r14/r15): the search as an inline helper returning a pointer
  with `break` out of the loop; writing the loop in the function body gives another prologue.
- With an iterator class (operator*/++/!=) for the search result: szText lands in rsi as wanted, but the node goes to
  rbx and the length to rdi (25 bytes differ). So the node's allocation weight must sit between the two forms.
- No effect: lambda predicate, string_view argument to Compare, RAII lock, C++17, const refs, a Node* result,
  comparison order, `n >= size` clamp. Worse: std::min (frame +0x10), a free Compare(p, n, q, m) helper.
