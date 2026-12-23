#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int unk0x04;                            // 0x04
    int id;                                 // 0x08
};

// The relation record between two units: a flag word at 0x04.
struct Node_14037F410
{
    int nUnk0x00;                           // 0x00
    unsigned int dwFlags;                   // 0x04
};
Node_14037F410* sub_000000014037EA50(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x000000014037EA50

struct Game_14041B130;
struct Unit_14041B130;
void sub_0000000140378EF0(Game_14041B130* pGame, void (*pfnCallback)(Game_14041B130*, Unit_14041B130*, Unit_14041B130*), Unit_14041B130* pUnit);   // 0x0000000140378EF0
// iblis: differs called with the packet as its argument, which the callback forwards to each client

struct Unit_14035EB80;
void sub_000000014035EB80(void* pUnused, Unit_14035EB80* pUnit, const char* szName);   // 0x000000014035EB80

#pragma pack(push, 1)
// Server packet 0x8C: the relation flags between two units.
struct Packet8C_140442B60
{
    unsigned char nHeader;                  // 0x00
    int dwUnitId;                           // 0x01
    int dwOtherId;                          // 0x05
    unsigned short wFlags;                  // 0x09
};
#pragma pack(pop)

inline int Id_140442B60(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

__forceinline void SendRelation_140442B60(Game_14041B130* pGame, int dwUnitId, int dwOtherId, unsigned short wFlags)
{
    Packet8C_140442B60 tPacket;
    tPacket.nHeader = 0x8C;
    tPacket.dwUnitId = dwUnitId;
    tPacket.dwOtherId = dwOtherId;
    tPacket.wFlags = wFlags;
    sub_0000000140378EF0(pGame, (void (*)(Game_14041B130*, Unit_14041B130*, Unit_14041B130*))sub_000000014035EB80, (Unit_14041B130*)&tPacket);
}

// Sets or clears relation flags on the player's record for pOther and sends packet 0x8C with the new flags.
// 0x000000014037EE70
void sub_000000014037EE70(Game_14041B130* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther, unsigned int nFlags, int bSet)
{
    Node_14037F410* pNode = sub_000000014037EA50(pUnit, pOther);
    if (pUnit != pOther && pNode)
    {
        unsigned int dwFlags = pNode->dwFlags;
        if (bSet)
            dwFlags |= nFlags;
        else
            dwFlags &= ~nFlags;
        pNode->dwFlags = dwFlags;
        SendRelation_140442B60(pGame, Id_140442B60(pUnit), Id_140442B60(pOther), (unsigned short)pNode->dwFlags);
    }
}
