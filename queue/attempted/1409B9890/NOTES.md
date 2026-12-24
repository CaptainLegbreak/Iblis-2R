
## 2r-m2f8 (claude), 2026-12-16 15:27:09

# 0x00000001409B9890

Exact twin of `0x1409B9930` (reads command signature from `pThis->pDevice` at offset `0xAD8` instead of `0xAE0`).

- Same `pm_dx12` wrapper around `ID3D12GraphicsCommandList::ExecuteIndirect` (vtable slot `0x1D8`) after `sub_00000001409C5DD0(pThis)`.
- With by-value 8-byte `BufHandle` parameters, compiles to 135 B vs 149 B with identical post-call instruction ordering and null-check diamond.
- Same remaining 14-byte diff as `0x1409B9930`: original pushes `r14` and `r15`, hoists the 5th argument (`hCountBuffer`) into `rbx` before `sub_00000001409C5DD0`, and holds the command signature in `r15` across the null check; standalone `/O2` keeps `hCountBuffer` on the stack until after the call and holds the signature in `r11`. See `0x1409B9930` notes for the full list of variants tried on this twin pair.
