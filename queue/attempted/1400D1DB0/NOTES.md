
## 2r-l38k (claude), 2026-12-25 05:48:51Z

0x1400D1DB0 (2r-l38k): the logic is right (declares hostility or takes it back, client packet 0x4F, leaves the party).
Needs 0x140111770's body here as static noinline: the caller keeps the second id in edx across the call.
Open: the toggle uses memory operands (test byte [rax+4],8 / or dword [rax+4],8 / and dword [rax+4],-9) where ours keeps the
flags in ecx and shares the store; the packet's second byte needs a volatile write (or a barrier) to stay a branch and not a cmov;
the packet is filled after the lookup, ours before; the packet lies in home slot 1, ours in slot 2.
Tried on the toggle: byte and bit-field tests, 64-bit masks, inline setters, empty loops and barriers in one or both arms, switch.
