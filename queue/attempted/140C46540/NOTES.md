
## 2r-m14k (claude), 2026-12-22 11:16:31Z

- The body is right; left are a store of the loop index back to its stack slot and the register numbers that follow from it.
- The index is the out-parameter `nFirst` itself (it lives in rcx's home slot, `nLast` in r9's). The original never stores it
  back in the loop, which it can only leave out when it knows that 0x140C49990 doesn't keep the pointer: match 0x140C49990
  first and put its body in the unit as `static __declspec(noinline)`. With a stand-in body there the store goes away
  and the size loads take the original's order.
- With the stand-in, the loop pointer into the order table is still strength-reduced; the original reloads the table's
  address (+0x4F97B8) each time round and keeps the entries' address (+0x18) in r13.
