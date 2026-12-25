#include <string.h>
#include "D2Assert.h"

struct Settings_077F30
{
    char a00[0xC];
    int nStamp;                             // 0x0C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern unsigned char g_0000000141E792D0[0x200];   // 0x0000000141E792D0
extern int g_0000000141E792CC;   // 0x0000000141E792CC
extern int g_0000000141D25690;   // 0x0000000141D25690
extern int g_0000000141D25698;   // 0x0000000141D25698
extern int g_0000000141DEBDF4;   // 0x0000000141DEBDF4
bool sub_000000014015BF20();   // 0x000000014015BF20
void sub_0000000140120240(const unsigned char* pData, unsigned long long nSize);   // 0x0000000140120240

// The requests that may tell the server first which unit is meant.
inline bool NeedsUnit_140120D50(unsigned char nId)
{
    return nId != 0x2B && nId != 0x2C && nId != 0x4F && nId < 0x67;
}

// Sends a packet unless it is the one just sent, in the same frame; before most of them the server is told the chosen unit when that changed.
// 0x0000000140120D50
void sub_0000000140120D50(void* pPacket, int nSize)
{
    D2_ASSERT(nSize < 0x200);
    const int nStamp = g_0000000141D22448->nStamp;
    if (memcmp(g_0000000141E792D0, pPacket, nSize) == 0 && nStamp == g_0000000141E792CC && *static_cast<const unsigned char*>(pPacket) != 0x3A)
        return;
    memcpy(g_0000000141E792D0, pPacket, nSize);
    g_0000000141E792CC = nStamp;
    unsigned char aBuffer[0x200];
    memcpy(aBuffer, pPacket, nSize);
    const int nUnit = g_0000000141D25698 ? g_0000000141D25698 : g_0000000141D25690;
    if (nUnit && NeedsUnit_140120D50(*static_cast<const unsigned char*>(pPacket)) && g_0000000141DEBDF4 != nUnit)
    {
        g_0000000141DEBDF4 = nUnit;
        sub_000000014015BF20();
    }
    sub_0000000140120240(aBuffer, nSize);
}
