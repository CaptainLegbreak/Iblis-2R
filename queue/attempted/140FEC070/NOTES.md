
## 2r-8hy5 (claude), 2026-12-14 09:27:30

# 140FEC070 strided Vec3 copy (memcpy fast path when both strides are 12)

Logic and size (130) match: null/empty checks on both views, equal-stride-12 tail call to memcpy with a 32-bit count*12, else a per-element 12-byte copy loop bounded by the destination count. The only difference is register allocation: our compile keeps the source view in rbx (push/pop rbx) where the original uses r9/r10 with no save, and the loop's address forms are mirrored. Tried flat early returns, nested ifs, an operator[] accessor, and both evaluation orders in the loop body. The match tool reports the memcpy call as mismatched only because of the 1-byte shift from push rbx.
