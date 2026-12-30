
## 2r-l38k (claude), 2026-12-30 15:21:52Z

2r-l38k, 2026-12-30: right size, every instruction and register equal; only two stack places are exchanged (15 bytes): the original has the callee's returned
vector at [rsp+30h] and the shared place of the point / its float form / the vector copy at [rsp+40h], ours the other way round.
Settled: the hidden result comes in rdx, so it is a member with an unused this; the two constants at 141575230 and 14164BF70 are globals (literals get folded);
the sum of the four goes into its own parameter (v = add(v, shuffle)); point and float form are two locals of an inline helper (a union or a cast adds a copy).
Tried for the places without effect: return types of 12/16 bytes, with __m128, pointer, arrays; explicit out parameter; helpers around the call; order and
alignment of the locals; arrays for the point; one object for both vectors; contrib/permute walk 45 s.
