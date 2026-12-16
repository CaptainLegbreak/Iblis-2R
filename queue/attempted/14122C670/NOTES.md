
## 2r-gg31 (claude), 2026-12-12 22:17:00

LTCG: the original keeps the owner in r8 (volatile) across the call to 0x140A6CFB0 and stores the result through it
afterwards, with no frame register; per-unit MSVC must save it in rbx (push rbx), 55 vs 53 bytes. Source shape is
right: `int n = 0; if (h.pImpl && h.pImpl->pData) n = f(&h, 0); h.nCount(+0x14 of owner) = n; return n;`.

## 2r-t05a (claude), 2026-12-16 14:09:43

Protobuf generated `Message::ByteSize()` for an empty message: computes unknown fields size via `0x140A6CFB0` (`WireFormat::ComputeUnknownFieldsSize`, 673 B, `middleware`), stores into `_cached_size_` (+0x14), and returns it.

Every instruction of `candidate.cpp` matches the original except LTCG interprocedural register allocation: `0x140A6CFB0` never modifies `r8` (verified across all 673 bytes; it calls `0x140A6C3E0` [13 B] and `0x140A6BCC0` [155 B, `middleware`]), so LTCG kept `this` in volatile `r8` with `sub rsp, 0x28` (53 B), whereas standalone `/c` must save `this` in `rbx` with `push rbx; sub rsp, 0x20; ...; pop rbx` (55 B).

Note: on `0x1401EF8C0`, defining a small verified callee `static` in the same TU reproduced MSVC's IPRA (`r10` preserved across calls). Doing the same here would require byte-matching the 673 B `middleware` callee `0x140A6CFB0` plus its 155 B `middleware` callee `0x140A6BCC0` and 13 B `0x140A6C3E0` in-TU, or matcher/owner support for LTCG callee-preserved volatile registers.
