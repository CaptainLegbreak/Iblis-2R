
## 2r-m2f8 (claude), 2026-12-16 15:26:02

# 0x0000000140A2C540

`pm_dx12` wrapper around `ID3D12GraphicsCommandList::ExecuteIndirect` (vtable slot 0x1D8), twin of `0x140A2C4A0` (device offset 0xAE0 vs 0xAD8).

- Calls verified `sub_0000000140A38AC0(pThis)` (state flush), loads the command signature from `pThis->pDevice` (+0x28 -> +0xAE0), resolves the optional count buffer's resource (`pCountBuffer ? pCountBuffer->pResource : nullptr`), invokes `ExecuteIndirect`, and returns `-1`.
- Passing the two buffer parameters as an 8-byte by-value handle struct (`BufHandle`) reproduces the exact post-call instruction order and null-check diamond (135 B vs 149 B).
- Remaining diff (14 bytes): the original pushes two extra callee-saved registers (`r14`, `r15`), loads the 5th argument (`hCountBuffer`) into `rbx` before `sub_0000000140A38AC0`, and holds the command signature in `r15` across the null check. Under standalone `/O2`, MSVC keeps `hCountBuffer` on the stack until after the call and holds the command signature in volatile `r11`.
- Tried: plain pointers vs by-value 8-byte `BufHandle`, C++14 vs C++17, virtual method vs explicit vtable function pointer, member function vs free function, ternary vs `if`/`else` vs two-branch `ExecuteIndirect`, inline `GetResource()` helper, and reading `hCountBuffer.p` into a local before the flush call. Likely an LTCG/PGO register-allocation difference.
