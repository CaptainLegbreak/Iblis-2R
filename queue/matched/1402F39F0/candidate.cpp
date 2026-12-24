#include "D2Assert.h"

struct Game;
struct Path_1402F39F0;
struct Holder_1402F39F0
{
    char unk0x00[0x08];
    Path_1402F39F0* pPath;                  // 0x08
};
struct D2UnitStrc
{
    char unk0x000[0x100];
    Holder_1402F39F0* pHolder;              // 0x100
};

#pragma pack(push, 1)
struct Packet_1402F39F0
{
    unsigned char nHeader;                  // 0x00
    unsigned short nX;                      // 0x01
    unsigned short nY;                      // 0x03
};
#pragma pack(pop)

int sub_00000001402F2410(Game* pGame, D2UnitStrc* pUnit, unsigned short nX, unsigned short nY, unsigned short* pOutX, unsigned short* pOutY);   // 0x00000001402F2410
int sub_00000001402F3750(Game* pGame, D2UnitStrc* pUnit, unsigned short nX, unsigned short nY, int bRun, Path_1402F39F0* pPath);   // 0x00000001402F3750

// The player asks to run to a location (a 5-byte packet): the target is checked and throttled, then the unit is
// sent there. Returns 3 for a packet of the wrong size, 1 when the unit has no path.
// 0x00000001402F39F0
int sub_00000001402F39F0(Game* pGame, D2UnitStrc* pUnit, const Packet_1402F39F0* pPacket, int nSize)
{
    unsigned short nX = 0;
    unsigned short nY = 0;
    if (nSize != 5)
        return 3;
    int nResult = sub_00000001402F2410(pGame, pUnit, pPacket->nX, pPacket->nY, &nX, &nY);
    if (nResult)
        return nResult;
    D2_ASSERT(pUnit);
    Path_1402F39F0* pPath = pUnit->pHolder->pPath;
    nResult = 1;
    if (pPath)
        nResult = sub_00000001402F3750(pGame, pUnit, nX, nY, 1, pPath);
    return nResult;
}
