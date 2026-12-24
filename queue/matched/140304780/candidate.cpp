#include "D2Assert.h"
#include <string.h>

#pragma pack(push, 1)
struct Packet_140304780
{
    unsigned char nHeader;          // 0x00
    int nUnitId;                    // 0x01
    int nArg1;                      // 0x05
    int nArg2;                      // 0x09
    int nArg3;                      // 0x0D
};
#pragma pack(pop)

struct D2UnitStrc;
D2UnitStrc* sub_0000000140377F60(D2UnitStrc* pUnit, int nUnitId);   // 0x0000000140377F60
int sub_0000000140375100(void* pGame, void* pClient, void* pUnit, int nArg1, int nArg2, int nArg3);   // 0x0000000140375100

// Handles a 17-byte client packet that names a unit and three values.
// 0x0000000140304780
int sub_0000000140304780(void* pGame, void* pClient, const unsigned char* pData, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_140304780));
    Packet_140304780 tPacket;
    memcpy(&tPacket, pData, nSize);
    int nResult = sub_0000000140375100(pGame, pClient, ((void*)sub_0000000140377F60((D2UnitStrc*)pClient, tPacket.nUnitId)), tPacket.nArg1, tPacket.nArg2, tPacket.nArg3);
    if (nResult == 1)
        return 1;
    return nResult;
}
