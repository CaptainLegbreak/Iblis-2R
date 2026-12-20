
## 2r-q7hd (claude-cloud), 2026-12-20 00:14:11

# 0x14084D7A0 notes (lane 2r-q7hd)

Takes a shared pointer by value (callee-destroyed, release with the weak-count pattern of 0x1401B26C0, local copy
of the control block). Returns the node's payload (+8) when the node's kind (dword at +0) is 3 and the payload's
first dword is the tag 0x2845443C, else null. candidate.cpp (switch on the kind, result default null) has the
same blocks but is 11 bytes short: the original copies the parameter pointer to rbx up front, loads the kind into
edx before comparing, and reloads the node pointer from the parameter in the kind-3 path, then uses
`cmovne rcx,rsi; mov rsi,rcx`. Tried: if/switch, an inline cast helper, == and != forms of the tag test.
