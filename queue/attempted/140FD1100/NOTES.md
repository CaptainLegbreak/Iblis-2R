
## 2r-d6o7 (claude-cloud9), 2026-12-13 09:11:15

Builds two 0x18-byte tagged values on the stack and calls 0x140FCC920(rdx, 0, r8 passed through, 3, 0, &A, &B):
A = {this->q@0, this->i@8, this->i@0xC, type 0x20}, B = {0, 0, type 0x21}.

- One value type with a union and two constructors (best.cpp) gives the r11 frame, the register zero stores and the
  right size (96 B) when A is declared before B.
- Still different: the original places B at rsp+0x40 and A at rsp+0x58 (and stores B's tag first); every form tried
  puts A at 0x40: separate struct types, one type, both named in either order, both temporaries bound to const&
  parameters, and each mix of named and temporary.
- Idea not tried: different alignment of the two types (B 16-aligned), or an array of two values.
