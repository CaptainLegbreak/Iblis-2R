#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x2230];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};
struct Point16
{
    unsigned short nX;
    unsigned short nY;
};
struct Holder
{
    D2UnitStrc** ppUnit;                    // 0x00
    bool bChanged;                          // 0x08
};
#pragma pack(push, 1)
struct Request
{
    char p00[8];
    unsigned int nUnitId;                   // 0x08
    char p0C[4];
    D2GameStrc* pGame;                      // 0x10
    unsigned char nHeader;                  // 0x18
    int n19;                                // 0x19
    int n1D;                                // 0x1D
    int n21;                                // 0x21
    unsigned short n25;                     // 0x25
    unsigned short n27;                     // 0x27
    unsigned short n29;                     // 0x29
    unsigned short n2B;                     // 0x2B
    unsigned char n2D;                      // 0x2D
    unsigned char n2E;                      // 0x2E
    unsigned char n2F;                      // 0x2F
    unsigned char aExtra[16];               // 0x30
};
#pragma pack(pop)
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x14C];
    D2UnitStrc* pListNext;                  // 0x158
};
void sub_0000000140357DC0(Holder* pHolder);   // 0x0000000140357DC0
// iblis: differs the definition names only the unit it reads through the holder
D2UnitStrc* sub_00000001403C3C30(D2UnitStrc* pUnit, int nUnitId);   // 0x00000001403C3C30
struct Extra_140359070 { unsigned char a[16]; };
void sub_00000001403BEB30(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg3, int n1D, unsigned char n2D, Point16 tA, const Extra_140359070* pExtra, int n19, bool b2F, bool b2FHi, bool bLast);   // 0x00000001403BEB30
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

struct GoldGuard
{
    Holder t;
    GoldGuard(D2UnitStrc*& pUnit) { t.ppUnit = &pUnit; t.bChanged = true; }
    ~GoldGuard() { sub_0000000140357DC0(&t); }
};

// Runs a player's request on an item and, if that left their gold as it was, sends it to them again.
// 0x0000000140359070
void sub_0000000140359070(Request* pRequest, const bool* pbValid)
{
    const bool bValid = *pbValid;
    D2UnitStrc* pUnit = FindUnit(pRequest->pGame, 0, pRequest->nUnitId);
    if (!pUnit)
        return;
    GoldGuard tGuard(pUnit);
    if (bValid)
    {
        tGuard.t.bChanged = false;
        const bool b2F = pRequest->n2F & 1;
        const bool b2FHi = (pRequest->n2F >> 1) & 1;
        const int n19 = pRequest->n19;
        const Point16 tA = {pRequest->n25, pRequest->n27};
        const unsigned char n2D = pRequest->n2D;
        const int n1D = pRequest->n1D;
        const int n21 = pRequest->n21;
        Extra_140359070 tExtra;
        for (int i = 0; i < 16; ++i) tExtra.a[i] = pRequest->aExtra[i];
        void* pArg3 = ((void*)sub_00000001403C3C30((D2UnitStrc*)pUnit, n21));
        sub_00000001403BEB30(pRequest->pGame, pUnit, pArg3, n1D, n2D < 5 ? n2D : 0xff, tA, &tExtra, n19, b2F, b2FHi, true);
    }
}
