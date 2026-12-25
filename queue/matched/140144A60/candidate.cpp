#include "D2Assert.h"
struct Unit;
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
extern int g_0000000141DEBCF0;   // 0x0000000141DEBCF0
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
struct D2UnitStrc;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
void sub_00000001402378D0(D2UnitStrc* pUnit, D2CoordStrc* pCoords);   // 0x00000001402378D0
struct Rect_140125EE0
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};
struct Layout_140125EE0
{
    unsigned nFlags;                        // 0x00
    Rect_140125EE0 tArea;                   // 0x04
    Rect_140125EE0 tMargins;                // 0x14
    int nOffsetX;                           // 0x24
    int nOffsetY;                           // 0x28
};
extern Layout_140125EE0* g_0000000141C79070;   // 0x0000000141C79070
inline Unit* GetNpc_140144A60()
{
    return g_0000000141DEBCF0 ? CLIENT_FindUnit(g_0000000141DEBCEC, 1) : nullptr;
}

inline Layout_140125EE0* GetLayout() { Layout_140125EE0* p = g_0000000141C79070; D2_ASSERT(p); return p; }
inline int Max(int a, int b) { return a > b ? a : b; }
// Where the NPC the player talks to stands on the screen, 150 above its feet. False without one.
// 0x0000000140144A60
bool sub_0000000140144A60(D2CoordStrc* pCoords)
{
    if (!GetNpc_140144A60())
        return false;
    sub_00000001402378D0(reinterpret_cast<D2UnitStrc*>(GetNpc_140144A60()), pCoords);
    Layout_140125EE0* pLayout = g_0000000141C79070;
    D2_ASSERT(pLayout);
    const int nOffsetX = pLayout->nOffsetX;
    pCoords->nY += -150 - pLayout->nOffsetY;
    pCoords->nX -= nOffsetX;
    if (pCoords->nY < 20) pCoords->nY = 20;
    return true;
}
