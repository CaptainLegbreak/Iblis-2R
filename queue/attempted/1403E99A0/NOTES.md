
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

## 2r-5fe7 (claude), 2026-12-22 11:58:23Z

# 0x1403E99A0

EQUAL with one proposed entry in build/ltcg_dropped_args.json: 0x00000001402DFBD0, argument 4 (counted from 0, [rsp+0x20]).
Evidence: its one call site (in 0x1403E99A0) stores nothing there and keeps the slot (frame 0x30); the callee only writes the slot (a byte 0xEF) before any read.
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};

enum D2C_UnitTypes { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_TILE };

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

struct Context_1403E99A0
{
    void* p00;                              // 0x00
    char pad08[8];
    D2UnitStrc* pUnit;                      // 0x10
};

void* sub_00000001402DFBD0(unsigned char nFlag, D2UnitStrc* pUnit, int nX, int nY, int nFifth);   // 0x00000001402DFBD0
void sub_00000001403DD160(void* pTarget, void* pResult);   // 0x00000001403DD160

// 0x00000001403E99A0
void sub_00000001403E99A0(unsigned char nFlag, Context_1403E99A0* pContext)
{
    D2UnitStrc* pUnit = pContext->pUnit;
    void* pResult = sub_00000001402DFBD0(nFlag, pUnit, UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit), 1);
    if (pResult)
        sub_00000001403DD160(pContext->p00, pResult);
}
```
