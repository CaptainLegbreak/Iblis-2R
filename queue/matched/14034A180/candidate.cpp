#include "D2Assert.h"
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct Game;
struct Client_14034A180;
void sub_00000001403482E0(Game* pGame, Client_14034A180* pClient, unsigned int nFirst, unsigned int nSecond, unsigned char nCount,
                          const unsigned char* pEntries, int nKind, void* p8, void* p9, void* p10);   // 0x00000001403482E0

#pragma pack(push, 1)
struct Packet_14034A180
{
    unsigned char nHeader;                  // 0x00
    unsigned int nFirst;                    // 0x01
    unsigned int nSecond;                   // 0x05
    unsigned char nCount;                   // 0x09
    unsigned char aEntries[0x700];          // 0x0A, 7 bytes each
};
#pragma pack(pop)

// Packet handler: copies the packet, checks its size against its entry count (7 bytes each) and passes the entries on
// as kind 4.
// 0x000000014034A180
void sub_000000014034A180(Game* pGame, Client_14034A180* pClient, const unsigned char* pData, int nSize)
{
    unsigned long long nLength = nSize;
    D2_ASSERT(nLength - 10 <= 0x700);
    Packet_14034A180 tPacket;
    memcpy(&tPacket, pData, nLength);
    D2_ASSERT(nLength == tPacket.nCount * 7ull + 0x11);
    sub_00000001403482E0(pGame, pClient, tPacket.nFirst, tPacket.nSecond, tPacket.nCount, tPacket.aEntries, 4, 0, 0, 0);
}
