
## 2r-5d28 (claude), 2026-12-23 06:03:46Z

Equal only with a barrier after the string constructor's call, which the verifier refuses. Without it 9 bytes differ at +0x11f, only the place of `mov rax,rbx`: ours
puts it before the store of n2D0, the original after. Tried: the tail as one struct, as two, set in the body, by a Reset(), empty loops after the call or between the stores, 460 climbing steps.
