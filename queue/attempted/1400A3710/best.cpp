#include "D2Assert.h"
struct Unit
{
    int dwUnitType;                         // 0x00
    int nClassId;                           // 0x04
    int id;                                 // 0x08
    int mode;                               // 0x0C
    char pad010[0x114];
    union
    {
        unsigned int flags;                 // 0x124
        struct
        {
            unsigned int nLow : 28;
            unsigned int bHasSound : 1;
            unsigned int bPlaying : 1;
            unsigned int nHigh : 2;
        } tBits;
    };
    char pad128[0x38];
    Unit* pNext;                            // 0x160
    char pad168[0x55];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Level_1400A3710
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct Drlg_1400A3710
{
    char pad00[0x90];
    Level_1400A3710* pLevel;                       // 0x90
};
struct Room_1400A3710
{
    char pad00[0x18];
    Drlg_1400A3710* pDrlgRoom;                     // 0x18
    char pad20[0x88];
    Unit* pFirst;                           // 0xA8
};
struct Linked_140067150
{
    char pad000[0x118];
    int n118;                               // 0x118
};
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
struct D2TxtRecord_0000000140254330
{
    char pad000[0x164];
    int n164;                               // 0x164
};
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char, unsigned);   // 0x0000000140254330
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x0000000140212520
void sub_00000001400A1780(Unit* pUnit, int nId, void* pArg);   // 0x00000001400A1780
extern bool g_0000000141C79047;   // 0x0000000141C79047
inline bool Has(unsigned int n, int nBit) { return (n >> nBit) & 1; }
inline bool Fresh(unsigned int n) { if (!(n & 0x10000000)) return false; if (n & 0x20000000) return false; return true; }
inline bool Test(Unit* p, unsigned int n) { return (p->flags & n) != 0; }
inline bool Fresh2(Unit* p) { return Test(p, 0x10000000) && !Test(p, 0x20000000); }
inline int GetLevel_1400A3710(Room_1400A3710* pRoom) { return pRoom->pDrlgRoom->pLevel->nLevelId; }

inline bool CanPlay(Unit* pUnit, Room_1400A3710* pRoom, unsigned char nVersion, int nClassId)
{
    switch (nClassId)
    {
    case 0x10B:
    {
        const unsigned char nAct = DATATBLS_GetActFromLevel(nVersion, GetLevel_1400A3710(pRoom));
        return nAct == 2 || nAct == 3;
    }
    case 0x16E:
        return pUnit->mode == 2;
    case 0x192:
        return GetLevel_1400A3710(pRoom) == 0x4A;
    }
    return true;
}
inline int GetA(Unit* pUnit, Room_1400A3710* pRoom, unsigned char nVersion)
{
    const int nClassId = pUnit->nClassId;
    D2TxtRecord_0000000140254330* pRecord = sub_0000000140254330(nVersion, nClassId);
    if (!pRecord->n164 || !CanPlay(pUnit, pRoom, nVersion, nClassId))
        return 0;
    return pRecord->n164;
}
inline int GetB(Unit* pUnit, unsigned char nVersion)
{
    Linked_140067150* pRecord = sub_0000000140067150(nVersion, pUnit->nClassId);
    return pRecord ? pRecord->n118 : 0;
}
// 0x00000001400A3710
void sub_00000001400A3710(Room_1400A3710* pRoom, void* pArg)
{
    D2_ASSERT(pRoom);
    for (Unit* pUnit = pRoom->pFirst; pUnit; pUnit = pUnit->pNext)
    {
        const unsigned char nVersion = pUnit->nItemsTxtVersion;
        const int nType = pUnit->dwUnitType;
        const unsigned int nFlags = pUnit->flags;
        if (!g_0000000141C79047 && !Fresh(nFlags))
            continue;
        pUnit->flags = nFlags | 0x20000000;
        switch (nType)
        {
        case 1:
            if (const int nId = GetB(pUnit, nVersion))
                sub_00000001400A1780(pUnit, nId, pArg);
            break;
        case 2:
            if (const int nId = GetA(pUnit, pRoom, nVersion))
                sub_00000001400A1780(pUnit, nId, pArg);
            break;
        }
    }
}
