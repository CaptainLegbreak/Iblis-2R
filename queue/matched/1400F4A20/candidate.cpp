#include "D2Assert.h"
struct Path_1400F4A20
{
    int n0, n4;
    int nX;
    int nY;                                 // 0x0C
};
struct Static_1400F4A20 { int a, b, c; int nY; };
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad04[0x34];
    Path_1400F4A20* pPath;                         // 0x38
};
struct Frame_1400F4A20
{
    char pad00[0x10];
    int nHeight;                            // 0x10
};
struct Request_1400F55C0
{
    int nKind;                              // 0x00
    int n04;
    char b08;                               // 0x08
    unsigned char b09;                      // 0x09
    short n0A, n0C, n0E;
    long long n10, n18, n20, n28, n30, n38, n40, n48; // 0x10
    Frame_1400F4A20* pCel;                       // 0x50
    int nUnit;                              // 0x58
    int n5C;
};
int GFXUTIL_ResolveUnitCelContext(void* p0, Request_1400F55C0* pRequest, void* pResult, int nIndex);   // 0x00000001400F3D00
int sub_0000000140C222E0(Request_1400F55C0* pRequest, void* p1, int n2);   // 0x0000000140C222E0
// iblis: differs the second argument is a flag here
extern float g_0000000141735940;   // 0x0000000141735940
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern int g_0000000141DD23BC;   // 0x0000000141DD23BC
inline void* StaticPath(D2UnitStrc* pUnit) { return pUnit->pPath; }
inline Path_1400F4A20* DynPath(D2UnitStrc* pUnit) { return pUnit->pPath; }
inline Path_1400F4A20* GetPath(D2UnitStrc* pUnit) { switch (pUnit->dwUnitType) { case 2: case 4: return (Path_1400F4A20*)StaticPath(pUnit); default: return DynPath(pUnit); } }
inline int GetSY(D2UnitStrc* pUnit) { Static_1400F4A20* p = reinterpret_cast<Static_1400F4A20*>(pUnit->pPath); return p ? p->nY : 0; }
inline int GetDY(D2UnitStrc* pUnit) { Path_1400F4A20* p = pUnit->pPath; return p->nY; }
inline int GetY_1400F4A20(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType) { case 2: case 4: case 5: return reinterpret_cast<Static_1400F4A20*>(pUnit->pPath)->nY; default: return pUnit->pPath->nY; }
}

// How many of the parts have a picture; the lowest line of them goes to pBottom.
// 0x00000001400F4A20
int sub_00000001400F4A20(D2UnitStrc* pUnit, const unsigned char* pCount, const unsigned char* pParts, int* pBottom, int nUnit, int nKind)
{
    int nFound = 0;
    for (int i = 0; i < *pCount; ++i, ++pParts)
    {
        const unsigned char nPart = *pParts;
        D2_ASSERT(nPart < 16);
        Request_1400F55C0 tRequest = {};
        tRequest.nUnit = nUnit;
        tRequest.nKind = nKind;
        tRequest.b09 = nPart;
        int nResult;
        if (!GFXUTIL_ResolveUnitCelContext(pUnit, &tRequest, &nResult, -1))
            continue;
        if (!sub_0000000140C222E0(&tRequest, reinterpret_cast<void*>(static_cast<unsigned long long>(!(g_0000000141DEF328 < 1.0f))), 1))
            continue;
        if (tRequest.pCel)
        {
            const int nBottom = GetY_1400F4A20(pUnit) + (tRequest.pCel->nHeight - g_0000000141DD23BC + 8);
            if (nBottom > *pBottom)
                *pBottom = nBottom;
            ++nFound;
        }
    }
    return nFound;
}
