#include "D2Assert.h"

struct Node_140C3D3B0
{
    Node_140C3D3B0* pNext;                      // 0x00
    unsigned int nKey;                          // 0x08
    unsigned int nValue;                        // 0x0C
};

struct Map_140C3D3B0
{
    unsigned long long nCount;                  // 0x00
    unsigned long long nBuckets;                // 0x08
    Node_140C3D3B0** ppBuckets;                 // 0x10

    static __forceinline unsigned long long Hash(unsigned long long n)
    {
        n *= 0xFF51AFD7ED558CCDull;
        n ^= n >> 33;
        n *= 0xC4CEB9FE1A85EC53ull;
        n ^= n >> 33;
        return n;
    }
    __forceinline const Node_140C3D3B0* Find(unsigned int nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        Node_140C3D3B0** ppNode = &ppBuckets[(nBuckets - 1) & Hash(nKey)];
        for (Node_140C3D3B0* pNode = *ppNode; pNode; pNode = *ppNode)
        {
            if (nKey == pNode->nKey)
                break;
            ppNode = &pNode->pNext;
        }
        return *ppNode;
    }
};

struct Registry_140C062C0
{
    char unk0x00[0x50B5B0];
    Map_140C3D3B0 tPlayers;                     // 0x50B5B0
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void* sub_000000014065E330();   // 0x000000014065E330
void sub_0000000140C2B320(void* pUnused, int nMessage, bool bAlways, void* pName);   // 0x0000000140C2B320

struct Options_140C3D3B0
{
    unsigned short nLow : 2;
    unsigned short bHardcore : 1;
    unsigned short nMiddle : 3;
    unsigned short bExpansion : 1;
    unsigned short nHigh : 9;
};
extern unsigned short g_0000000141D6795D;   // 0x0000000141D6795D
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0

__forceinline int GetModeFlags_140C3D3B0(int nMode)
{
    switch (nMode)
    {
    case 1:
        return 0;
    case 2:
        return 4;
    case 3:
        return 8;
    default:
        D2_ASSERT(false);
        return 0;
    }
}

// The command that shows the uber Diablo's progress for this kind of game.
// 0x0000000140C3D3B0
void sub_0000000140C3D3B0()
{
    const Registry_140C062C0* pRegistry = sub_0000000140C062C0();
    const Map_140C3D3B0& tPlayers = pRegistry->tPlayers;
    const Options_140C3D3B0& tOptions = reinterpret_cast<const Options_140C3D3B0&>(g_0000000141D6795D);
    const int nMode = g_0000000141D67CD0;
    const bool bHardcore = tOptions.bHardcore;
    const bool bExpansion = tOptions.bExpansion;
    const unsigned int nMore = GetModeFlags_140C3D3B0(nMode);
    unsigned int nKey = bHardcore;
    if (bExpansion)
        nKey |= 2;
    nKey |= nMore;
    const Node_140C3D3B0* pNode = tPlayers.Find(nKey);
    const unsigned int nValue = pNode ? pNode->nValue : 0;
    char* pStrings = static_cast<char*>(sub_000000014065E330());
    sub_0000000140C2B320(nullptr, nValue < 6 ? nValue : 6, false, pStrings + 0xC3AC0);
}
