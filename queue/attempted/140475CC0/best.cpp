struct D2ActiveRoomStrc;
struct Room_1402AB0A0;
struct D2DynamicPathStrc { unsigned short unknown0; unsigned short nX; unsigned short unknown4; unsigned short nY; char unknown[0x20-8]; D2ActiveRoomStrc* pRoom; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char unknown[8]; int nX; int nY; };
struct D2UnitStrc { int dwUnitType; char unknown[0x38-4]; union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; char gap[0x124-0x40]; unsigned int dwFlags; };
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x000000014027EBF0
void sub_00000001402AC920(Room_1402AB0A0* pRoom, int nX, int nY, int nMask); // 0x00000001402AC920
inline int PATH_GetX(D2DynamicPathStrc* pPath) { if (!pPath) return 0; return pPath->nX; }
inline int PATH_GetY(D2DynamicPathStrc* pPath) { if (!pPath) return 0; return pPath->nY; }
// Inlined coordinate accessors from Units.cpp; static and dynamic paths have different coordinate encodings.
inline int UNITS_GetX(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nX; default: return PATH_GetX(pUnit->pDynamicPath); } }
inline int UNITS_GetY(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nY; default: return PATH_GetY(pUnit->pDynamicPath); } }
// 0x0000000140475CC0
int sub_0000000140475CC0(void* pUnused, D2UnitStrc* pUnit)
{
    if (pUnit) pUnit->dwFlags &= ~0xEu;
    int nY = UNITS_GetY(pUnit);
    int nX = UNITS_GetX(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (pRoom) sub_00000001402AC920(reinterpret_cast<Room_1402AB0A0*>(pRoom), nX, nY, 0x1000);
    return 1;
}
