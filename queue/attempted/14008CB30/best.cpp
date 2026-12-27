#include <atomic>
struct StatList;
struct StatRecord;
struct D2UnitStrc;
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char pad010[0x88 - 0x10];
    StatList* pStatList;                    // 0x088
    char pad090[0x124 - 0x90];
    unsigned int flags;                     // 0x124
    char pad128[0x1BD - 0x128];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
int sub_000000014006D0B0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue);   // 0x000000014006D0B0
struct Level_14006E900
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct RoomEx_14008CB30
{
    char unk0x000[0x90];
    Level_14006E900* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    RoomEx_14008CB30* data;                  // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
struct sub_0000000140C6D100_Link
{
    char _unk0x00[0x4];
    int nType;                              // 0x04
    int dwUnitId;                           // 0x08
    unsigned int dwOwnerId;                 // 0x0C
    char _unk0x10[0x0C];
    int nLife;                              // 0x1C
    char _unk0x20[0x10];
    sub_0000000140C6D100_Link* pNext;       // 0x30
};
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0

int sub_000000014006E360(Unit* pUnit);   // 0x000000014006E360

inline int IsInTown_14008CB30(D2ActiveRoomStrc* pRoom)
{
    if (pRoom)
    {
        switch (pRoom->data->pLevel->nLevelId)
        {
        case 1:
        case 40:
        case 75:
        case 103:
        case 109:
            return 1;
        }
    }
    return 0;
}
inline bool IsHostile_14008CB30(Unit* pPlayer, Unit* pUnit)
{
    if (!(pUnit->flags & 4) || !sub_000000014006D0B0(reinterpret_cast<D2UnitStrc*>(pPlayer), reinterpret_cast<D2UnitStrc*>(pUnit), -1))
        return false;
    return !IsInTown_14008CB30(UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(pPlayer)));
}
inline int GetPetLife_14008CB30(int nUnitId)
{
    for (sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0; pLink; pLink = pLink->pNext)
    {
        if (pLink->dwUnitId == nUnitId)
            return pLink->nLife;
    }
    return 0;
}
inline int Max_14008CB30(int a, int b) { return a > b ? a : b; }
inline int Min_14008CB30(int a, int b) { return a < b ? a : b; }
inline int Clamp_14008CB30(int nValue, int nMin, int nMax) { return Min_14008CB30(Max_14008CB30(nValue, nMin), nMax); }
inline bool IsDead_14008CB30(Unit* pUnit)
{
    return (pUnit->flags & 0x10000) || pUnit->mode == 0 || pUnit->mode == 12;
}

inline int PetLife(int nUnitId)
{
    int n = 0;
    for (sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0; pLink; pLink = pLink->pNext) { if (pLink->dwUnitId == nUnitId) { n = pLink->nLife; break; } }
    return n;
}
inline void PetLife2(int nUnitId, int* pn)
{
    for (sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0; pLink; pLink = pLink->pNext) { if (pLink->dwUnitId == nUnitId) { *pn = pLink->nLife; return; } }
}
inline int Scale(int nPercent, int nWidth, int nMin) { return Clamp_14008CB30(nPercent * nWidth / 100, nMin, nWidth); }
inline int PetLife3(Unit* pUnit) { for (sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0; pLink; pLink = pLink->pNext) { if (pLink->dwUnitId == pUnit->id) return pLink->nLife; } return 0; }
struct Box { int nLife; Box() : nLife(0) {} operator int() const { return nLife; }
    void Find(int nId) { for (sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0; pLink; pLink = pLink->pNext) { if (pLink->dwUnitId == nId) { nLife = pLink->nLife; return; } } } };
struct Box2 { int nLife; };
inline void FindBox(int nId, Box& t) { for (sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0; pLink; pLink = pLink->pNext) { if (pLink->dwUnitId == nId) { t.nLife = pLink->nLife; return; } } }
inline Box Zero() { return Box(); }
struct Box3 { int nLife; sub_0000000140C6D100_Link* pFound; };
inline sub_0000000140C6D100_Link* Find3(int nId) { for (sub_0000000140C6D100_Link* p = g_0000000141DEAAD0; p; p = p->pNext) if (p->dwUnitId == nId) return p; return nullptr; }
inline int Scale2(int n, int nWidth, int nMin) { const int nValue = n * nWidth / 100; if (nValue > nMin) nMin = nValue; if (nMin < nWidth) nWidth = nMin; return nWidth; }
inline int Normal(Unit* pUnit, int nWidth, int nMin) { return Clamp_14008CB30(sub_000000014006E360(pUnit) * nWidth / 100, nMin, nWidth); }
// How far a monster's life bar is filled, on a scale of its own.
// 0x000000014008CB30
int sub_000000014008CB30(Unit* pUnit, int nWidth, int nMin)
{
    Box t;
    if (pUnit && pUnit->dwUnitType == 1 && !IsDead_14008CB30(pUnit))
    {
        Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
        const bool bHostile = IsHostile_14008CB30(pPlayer, pUnit);
        PetLife2(pUnit->id, &t.nLife);
        if (!bHostile && t.nLife > 0)
            return Clamp_14008CB30(t.nLife * nWidth / 100, nMin, nWidth);
        return Clamp_14008CB30(sub_000000014006E360(pUnit) * nWidth / 100, nMin, nWidth);
    }
    return t.nLife;
}
