#include "D2Assert.h"

struct PointU
{
    unsigned int x;                         // 0x00
    unsigned int y;                         // 0x04
};
struct PointI
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};
#pragma pack(push, 1)
struct Path
{
    PointU pData;                        // 0x00
    int nClientX;                           // 0x08
    int nClientY;                           // 0x0C
    char unk0x10[0x20];
    int n30;                            // 0x30
    int n34;                              // 0x34
    char unk0x38[0x10];
    unsigned int dwFlags;                     // 0x48
    char unk0x4C[4];
    int nType;                               // 0x50
    char unk0x54[0x3A];
    PointI direction;                       // 0x8E
    PointI step;                            // 0x96
    char unk0x9E[2];
    int velocity;                           // 0xA0
};
#pragma pack(pop)
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x38 - 0x04];
    Path* pPath;                            // 0x38
};

void sub_0000000140245E30(Path* pPath);   // 0x0000000140245E30
__declspec(noalias) int sub_0000000140245330(Path* pPath, PointU* pStep);   // 0x0000000140245330
// noalias (non-original): the link knew that the callee keeps nothing of the step it writes
int sub_0000000140244E60(Path* p, int normalize, int force);   // 0x0000000140244E60

inline Path* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pPath;
}
// Moves a unit one step along its path, and turns it to the next point when it reached one.
// 0x00000001402465C0
void sub_00000001402465C0(D2UnitStrc* pUnit, void* pUnused, bool bForce, bool bAdvance)
{
    Path* pPath = UNITS_GetDynamicPath(pUnit);
    if (!pPath || !(pPath->dwFlags & 0x20) || pPath->n34 <= 0 || !pPath->velocity || pPath->n30 >= pPath->n34)
        return;
    sub_0000000140245E30(pPath);
    if (!pPath->step.x && !pPath->step.y)
        return;
    PointU tPosition;
    const int bReached = sub_0000000140245330(pPath, &tPosition);
    const PointU tFrom = pPath->pData;
    const unsigned int nNewX = tPosition.x + tFrom.x;
    const unsigned int nNewY = tPosition.y + tFrom.y;
    tPosition.x = nNewX;
    tPosition.y = nNewY;
    if (bReached && bAdvance)
        ++pPath->n30;
    pPath->pData = tPosition;
    const PointU tNew = tPosition;
    pPath->nClientX = (int)((nNewX >> 11) - (tNew.y >> 11)) >> 1;
    pPath->nClientY = ((nNewX >> 11) + (tNew.y >> 11)) >> 2;
    if (bAdvance && pPath->nType != 4 && pPath->n30 < pPath->n34)
        sub_0000000140244E60(pPath, bForce, bForce);
}
