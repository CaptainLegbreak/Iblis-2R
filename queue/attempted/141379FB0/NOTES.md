
## 2r-8hy5 (claude), 2026-12-22 05:22:13Z

# 141379FB0 (2r-8hy5)

Copies the pending callable at this+0x38 into a local (word = 1, then 1400781C0), destroys the member,
then calls the copy's slot 1, or with an empty copy posts message 0x600000001 with *arg to
[this+8]+0x210 slot 2; then destroys the copy. 0x28-byte char storage gives the /GS cookie.

candidate.cpp is 10 bytes short: the original tests emptiness with `test cl,1` / `and` and then recomputes
the target from `movzx eax,cl; test al,1` (two separate tag reads); ours reuses the first test.
Tried: a separate Empty() test, operator() with a byte tag read, a bool variable.
