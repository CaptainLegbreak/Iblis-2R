
## 2r-m2f6 (claude), 2026-12-16 15:22:19

# 0x00000001403E99A0

Reconstructed with inlined `UNITS_GetXPosition` / `UNITS_GetYPosition` (calling `0x1402DFBD0(nFlag, pUnit, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit))`, then tail-calling `0x1403DD160(pContext->p00, pResult)` if non-null).

## Remaining diff (3 bytes, same 149-byte size)
Every single instruction, register, offset, and branch matches except the stack frame size:
- Ours: `sub rsp, 0x20` and two `add rsp, 0x20`.
- Original: `sub rsp, 0x30` and two `add rsp, 0x30`, with no instruction in the function ever reading or writing `[rsp+0x20..0x2F]`.

## Unlisted LTCG dropped 5th argument on callee `0x1402DFBD0`
Verified across the `.text` section: `0x1402DFBD0` has only **1 direct call site** in the entire image (`0x1403E9A15`, inside this function).
In `0x1402DFBD0`, the 5th stack parameter slot is overwritten with a constant (`0xEF`) without being read first, indicating single-caller LTCG constant propagation / dropped 5th stack argument: LTCG removed the caller's `[rsp+0x20]` store while keeping the `0x30`-byte frame allocation.
`0x1402DFBD0` is not listed in `build/ltcg_dropped_args.json`. Releasing rather than faking the callee prototype.
