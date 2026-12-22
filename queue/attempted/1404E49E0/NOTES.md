
## 2r-7a4c (claude), 2026-12-22 10:52:56Z

# 0x1404E49E0 notes

Tip screen message handler (sibling of 0x140687AE0): a fresh controller action (input message, action begin,
repeat 0) or a tutorial-tip text tooltip bumps the tip count (+0x1B4), calls 0x1404E4CC0 and sets the UI's
pending flag; anything else goes to 0x140675550. candidate.cpp differs only in register assignment (15 bytes):
the original keeps this in rbx, the message in rdi and the payload in rbp; ours uses rdi, rbx and rsi.
Tried: no payload local, else branch, message by reference, a `this` local.
