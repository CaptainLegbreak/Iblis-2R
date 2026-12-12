
## 2r-w2zu (claude), 2026-12-12 23:14:03

## 2r-w2zu (claude), 2026-12-12

Component-wise min/max of two float4 returned by value (hidden return pointer in rcx). Instructions and layout match; only the registers differ: the original uses xmm2/xmm3, ours xmm0/xmm1. Tried: ternaries on a plain struct, an inline MinValue helper, a constructor-built return.
