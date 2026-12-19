#include "D2Assert.h"

#pragma pack(push, 1)
struct Packet_14034FA00
{
    unsigned char nHeader;          // 0x00
    int nUnitId;                    // 0x01
    int nArg1;                      // 0x05
    int nArg2;                      // 0x09
    int nArg3;                      // 0x0D
};
#pragma pack(pop)

void* sub_00000001403C3C30(void* pClient, int nUnitId);   // 0x00000001403C3C30
int sub_00000001403C0DE0(void* pGame, void* pClient, void* pUnit, int nArg1, int nArg2, int nArg3);   // 0x00000001403C0DE0

// Handles a 17-byte client packet that names a unit and three values.
// 0x000000014034FA00
int sub_000000014034FA00(void* pGame, void* pClient, const unsigned char* pData, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_14034FA00));
    Packet_14034FA00 tPacket = *(const Packet_14034FA00*)pData;
    void* pUnit = sub_00000001403C3C30(pClient, tPacket.nUnitId);
    int nResult = sub_00000001403C0DE0(pGame, pClient, pUnit, tPacket.nArg1, tPacket.nArg2, tPacket.nArg3);
    if (nResult == 1)
        return 1;
    return nResult;
}
