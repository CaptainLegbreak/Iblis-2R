# 0x14007A100 median of three strings (pointer + length), by memcmp then length

Best: candidate.cpp. Control flow, compare order, the min (`right < left ? right : left`) and the returned
references are right; 281 vs 303.

The rest is register caching: the original reads a.data, a.size, b.data, b.size before the first memcmp and
c.data, c.size after it, keeps all six in callee-saved registers (plus (int) copies of a.size and b.size), and spills
the three argument pointers to their home slots to return them. Ours reloads the fields from the arguments after each
call instead.

Tried: fields cached in locals (c read after the first compare, several load orders), `#pragma function(memcmp)`
with and without the locals (gets the spills but flips the min's cmov and register roles), compare by value
(copies through xmm), local struct copies. The verified median 0x140AF6FC0 has the same shape for 9-byte keys.
