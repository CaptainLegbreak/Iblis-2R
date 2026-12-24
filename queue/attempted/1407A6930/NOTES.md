
## 2r-pty9 (claude), 2026-12-19 23:27:43

# 0x1407A6930 quoted-string / bare-word tokenizer

Same size as the original (346 bytes) and the same control flow. Only the error
branch differs: the original keeps the bad character in ecx and the address in rdx,
loads "missing \"" into r9 before the format string, and picks the format with a
jne between two lea rdx. Ours swaps rcx/rax there and loads the format first.

Tried: separate calls per case (closest), a ternary format (gives cmov), a forceinline
error helper taking the "what" string, unsigned char / int for the character, an
indexed load instead of pointer arithmetic. None changed the error-branch scheduling.

Key facts: the error result becomes the token length and the return is result+1;
on a closing quote the return is i+2 and the length i. The bare-word loop needs the
`c != '\\'` test first so the escape case sits after the class checks.
