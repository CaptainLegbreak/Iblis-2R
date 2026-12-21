
## 2r-cl07 (claude), 2026-12-21 04:38:27Z

# 0x1411D1D40 (ByteSize with a oneof)

v1.cpp has the right logic and layout up to the oneof. Left: the original keeps the running
total in r8 and pThis in r9 across the calls to 0x140A6BCC0 (VarintSize64) and 0x140A6CFB0
(the unknown-field set's Size()), which needs LTCG's knowledge that neither touches r8/r9.
The noinline VarintSize64 body is in the unit, but 0x140A6CFB0 is a large function (it walks
every unknown field), so ours saves the total in rbx. IPRA family.
