#include "D2Assert.h"
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct Game;
struct Client_1402FEF20;
void sub_00000001402FD060(Game* pGame, Client_1402FEF20* pClient, unsigned int nFirst, unsigned int nSecond, unsigned char nCount,
                          const unsigned char* pEntries, int nKind, void* p8, void* p9, void* p10);   // 0x00000001402FD060

#pragma pack(push, 1)
struct Packet_1402FEF20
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
// 0x00000001402FEF20
void sub_00000001402FEF20(Game* pGame, Client_1402FEF20* pClient, const unsigned char* pData, int nSize)
{
    unsigned long long nLength = nSize;
    D2_ASSERT(nLength - 10 <= 0x700);
    Packet_1402FEF20 tPacket;
    memcpy(&tPacket, pData, nLength);
    D2_ASSERT(nLength == tPacket.nCount * 7ull + 0x11);
    sub_00000001402FD060(pGame, pClient, tPacket.nFirst, tPacket.nSecond, tPacket.nCount, tPacket.aEntries, 4, 0, 0, 0);
}
