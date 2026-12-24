#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int unk0x04;                            // 0x04
    int id;                                 // 0x08
};

// The relation record between two units: a flag word at 0x04.
struct Node_140333B90
{
    int nUnk0x00;                           // 0x00
    unsigned int dwFlags;                   // 0x04
};
Node_140333B90* sub_00000001403331D0(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x00000001403331D0

struct Game_1403C2B40;
struct Unit_1403C2B40;
void sub_000000014032D800(Game_1403C2B40* pGame, void (*pfnCallback)(Game_1403C2B40*, Unit_1403C2B40*, Unit_1403C2B40*), Unit_1403C2B40* pUnit);   // 0x000000014032D800
// iblis: differs called with the packet as its argument, which the callback forwards to each client

struct Unit_140313930;
void sub_0000000140313930(void* pUnused, Unit_140313930* pUnit, const char* szName);   // 0x0000000140313930

#pragma pack(push, 1)
// Server packet 0x8C: the relation flags between two units.
struct Packet8C_1403F7510
{
    unsigned char nHeader;                  // 0x00
    int dwUnitId;                           // 0x01
    int dwOtherId;                          // 0x05
    unsigned short wFlags;                  // 0x09
};
#pragma pack(pop)

inline int Id_1403F7510(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

__forceinline void SendRelation_1403F7510(Game_1403C2B40* pGame, int dwUnitId, int dwOtherId, unsigned short wFlags)
{
    Packet8C_1403F7510 tPacket;
    tPacket.nHeader = 0x8C;
    tPacket.dwUnitId = dwUnitId;
    tPacket.dwOtherId = dwOtherId;
    tPacket.wFlags = wFlags;
    sub_000000014032D800(pGame, (void (*)(Game_1403C2B40*, Unit_1403C2B40*, Unit_1403C2B40*))sub_0000000140313930, (Unit_1403C2B40*)&tPacket);
}

// Sets or clears relation flags on the player's record for pOther and sends packet 0x8C with the new flags.
// 0x00000001403335F0
void sub_00000001403335F0(Game_1403C2B40* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther, unsigned int nFlags, int bSet)
{
    Node_140333B90* pNode = sub_00000001403331D0(pUnit, pOther);
    if (pUnit != pOther && pNode)
    {
        unsigned int dwFlags = pNode->dwFlags;
        if (bSet)
            dwFlags |= nFlags;
        else
            dwFlags &= ~nFlags;
        pNode->dwFlags = dwFlags;
        SendRelation_1403F7510(pGame, Id_1403F7510(pUnit), Id_1403F7510(pOther), (unsigned short)pNode->dwFlags);
    }
}
