
## 2r-lanes0709-esk (esk), 2026-12-16 19:16:38

Coordinate-source160 B leaf fully reconstructed: sourcex0/y4/typebyte8; type1 storedcoords, type2 UnitGetX thenGetY, default(0,0);8-byte POD return. Exact Codex Path.cpp assert-bearing getters used andallinternalasserts fold underunitpathguards. Baseline152 B, original160. Main difference sourceunitR10/typeR9/zeroRAX vsoriginalunitR9/typeR8/zeroR10; unitcompilercoalescesnull-path stores/defaultreturn. Explicitfieldzeroing/unionview/outparamadapterall152. Nontrivial defaultctor137 B changesMSVC return ABI (reject; PODrequired). Source preservedbelow because matcher leafend mismatch hasno numericdistance. No volatile/opaque/padding tricks.

```cpp
#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct Room_140263330;
struct D2DynamicPathStrc { unsigned short unknown0; unsigned short nX; unsigned short unknown4; unsigned short nY; char unknown[0x20-8]; D2ActiveRoomStrc* pRoom; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char unknown[8]; int nX; int nY; };
struct D2UnitStrc { int dwUnitType; char unknown[0x38-4]; union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; char gap[0x124-0x40]; unsigned int dwFlags; };
// PATH_GetX/YPosition from Codex Path.cpp (006488C0/00648900), inlined by LTCG.
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nY; }
// Coordinate accessors from Codex Units.cpp, preserving their original branches.
inline int UNITS_GetX(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nX; default: if (pUnit->pDynamicPath) return PATH_GetXPosition(pUnit->pDynamicPath); return 0; } }
inline int UNITS_GetY(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nY; default: if (pUnit->pDynamicPath) return PATH_GetYPosition(pUnit->pDynamicPath); return 0; } }
struct D2CoordinateSource { int nX; int nY; unsigned char nType; };
struct D2CoordinateResult { int nX; int nY; };
// 0x0000000140293FE0
D2CoordinateResult sub_0000000140293FE0(D2CoordinateSource* pSource, D2UnitStrc* pUnit)
{
    D2CoordinateResult result = {};
    switch (pSource->nType)
    {
    case 1: result.nX=pSource->nX; result.nY=pSource->nY; break;
    case 2: result.nX=UNITS_GetX(pUnit); result.nY=UNITS_GetY(pUnit); break;
    }
    return result;
}

```
