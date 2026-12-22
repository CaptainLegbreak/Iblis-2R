#include "D2Assert.h"

struct Game;
struct Path_14033E760;
struct Holder_14033E760
{
    char unk0x00[0x08];
    Path_14033E760* pPath;                  // 0x08
};
struct D2UnitStrc
{
    char unk0x000[0x100];
    Holder_14033E760* pHolder;              // 0x100
};

#pragma pack(push, 1)
struct Packet_14033E760
{
    unsigned char nHeader;                  // 0x00
    unsigned short nX;                      // 0x01
    unsigned short nY;                      // 0x03
};
#pragma pack(pop)

int sub_000000014033D1C0(Game* pGame, D2UnitStrc* pUnit, unsigned short nX, unsigned short nY, unsigned short* pOutX, unsigned short* pOutY);   // 0x000000014033D1C0
int sub_000000014033E4C0(Game* pGame, D2UnitStrc* pUnit, unsigned short nX, unsigned short nY, int bRun, Path_14033E760* pPath);   // 0x000000014033E4C0

// The player asks to run to a location (a 5-byte packet): the target is checked and throttled, then the unit is
// sent there. Returns 3 for a packet of the wrong size, 1 when the unit has no path.
// 0x000000014033E760
int sub_000000014033E760(Game* pGame, D2UnitStrc* pUnit, const Packet_14033E760* pPacket, int nSize)
{
    unsigned short nX = 0;
    unsigned short nY = 0;
    if (nSize != 5)
        return 3;
    int nResult = sub_000000014033D1C0(pGame, pUnit, pPacket->nX, pPacket->nY, &nX, &nY);
    if (nResult)
        return nResult;
    D2_ASSERT(pUnit);
    Path_14033E760* pPath = pUnit->pHolder->pPath;
    nResult = 1;
    if (pPath)
        nResult = sub_000000014033E4C0(pGame, pUnit, nX, nY, 1, pPath);
    return nResult;
}
