
## 2r-cz7q (claude), 2026-12-20 02:26:13

# 0x14091FAE0 (Reserve, 12-byte {int, int, float} elements) — chat 2r-cz7q

Everything but the element copy matches with the 0x1406E82D0 Reserve form (best.cpp, 258 vs 266 B).
The original copies each element in member order a, b, c with the float through xmm0 (movss), and walks a second
source pointer at +8 (`lea r9,[src+8]`, reading b as [r9-4] and c as [r9-0xc] after the increment).
- Member-wise copy ctor, body assignments, a float setter: b and c as plain dword moves (258 B).
- Delegating to an (int, int, float) ctor or a placement-new (int, float) pair: movss appears but the arguments are
  evaluated right to left (c first, 262 B).
- std::pair<int, float> member: 251 B.
