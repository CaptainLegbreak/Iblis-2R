#include "D2Assert.h"
#include <cstring>
struct List_140120E80
{
    char pad00[2];
    unsigned short nFirst;                  // 0x02
    char pad04[2];
    unsigned short nSecond;                 // 0x06
    char pad08[0x34 - 0x08];
    unsigned char nCount;                   // 0x34
    char pad35[0xC8 - 0x35];
    int aValues[1];                         // 0xC8
};
#pragma pack(push, 1)
struct Packet_140120E80
{
    unsigned char nId;                      // 0x00
    unsigned short nX;                      // 0x01
    unsigned short nY;                      // 0x03
    unsigned short nFirst;                  // 0x05
    unsigned short nSecond;                 // 0x07
    unsigned char nCount;                   // 0x09
    int aValues[50];                        // 0x0A
};
#pragma pack(pop)
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50

inline unsigned char Min8(unsigned char a, unsigned char b) { return a > b ? b : a; }
inline void CopyInto(Packet_140120E80& t, const List_140120E80* pList) { unsigned char nCount = 0; if (pList) { const int* pFrom = pList->aValues; const unsigned char nHas = pList->nCount; if (nHas) { const unsigned int m = nHas > 50 ? 50 : nHas; nCount = static_cast<unsigned char>(m); const unsigned int nSize = static_cast<unsigned char>(m) * 4u; memcpy(t.aValues, pFrom, nSize); if (nSize + 10 > 0xFF) nCount = 0; } } t.nCount = nCount; }
// Sends a list of up to fifty numbers with two spots.
// 0x0000000140120E80
void sub_0000000140120E80(unsigned char nId, unsigned short nX, unsigned short nY, const List_140120E80* pList, bool bValues)
{
    Packet_140120E80 tPacket;
    memset(tPacket.aValues, 0, sizeof(tPacket.aValues));
    tPacket.nId = nId;
    tPacket.nX = nX;
    tPacket.nY = nY;
    if (bValues)
        CopyInto(tPacket, pList);
    else
        tPacket.nCount = 0;
    D2_ASSERT(pList);
    tPacket.nFirst = pList->nFirst;
    tPacket.nSecond = pList->nSecond;
    sub_0000000140120D50(&tPacket, sizeof(tPacket));
}
