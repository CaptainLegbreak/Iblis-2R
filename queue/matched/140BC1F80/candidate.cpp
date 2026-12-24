#include "D2Assert.h"

struct Node_140BC1F80
{
    Node_140BC1F80* pNext;                      // 0x00
    unsigned int nKey;                          // 0x08
    unsigned int nValue;                        // 0x0C
};

struct Map_140BC1F80
{
    unsigned long long nCount;                  // 0x00
    unsigned long long nBuckets;                // 0x08
    Node_140BC1F80** ppBuckets;                 // 0x10

    static __forceinline unsigned long long Hash(unsigned long long n)
    {
        n *= 0xFF51AFD7ED558CCDull;
        n ^= n >> 33;
        n *= 0xC4CEB9FE1A85EC53ull;
        n ^= n >> 33;
        return n;
    }
    __forceinline const Node_140BC1F80* Find(unsigned int nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        Node_140BC1F80** ppNode = &ppBuckets[(nBuckets - 1) & Hash(nKey)];
        for (Node_140BC1F80* pNode = *ppNode; pNode; pNode = *ppNode)
        {
            if (nKey == pNode->nKey)
                break;
            ppNode = &pNode->pNext;
        }
        return *ppNode;
    }
};

struct Registry_140B8B7B0
{
    char unk0x00[0x50B5B0];
    Map_140BC1F80 tPlayers;                     // 0x50B5B0
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void* sub_00000001405EE970();   // 0x00000001405EE970
void sub_0000000140BB0430(void* pUnused, int nMessage, bool bAlways, void* pName);   // 0x0000000140BB0430

struct Options_140BC1F80
{
    unsigned short nLow : 2;
    unsigned short bHardcore : 1;
    unsigned short nMiddle : 3;
    unsigned short bExpansion : 1;
    unsigned short nHigh : 9;
};
extern unsigned short g_0000000141C7874C;   // 0x0000000141C7874C
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF

__forceinline int GetModeFlags_140BC1F80(int nMode)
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
// 0x0000000140BC1F80
void sub_0000000140BC1F80()
{
    const Registry_140B8B7B0* pRegistry = sub_0000000140B8B7B0();
    const Map_140BC1F80& tPlayers = pRegistry->tPlayers;
    const Options_140BC1F80& tOptions = reinterpret_cast<const Options_140BC1F80&>(g_0000000141C7874C);
    const int nMode = g_0000000141C78ABF;
    const bool bHardcore = tOptions.bHardcore;
    const bool bExpansion = tOptions.bExpansion;
    const unsigned int nMore = GetModeFlags_140BC1F80(nMode);
    unsigned int nKey = bHardcore;
    if (bExpansion)
        nKey |= 2;
    nKey |= nMore;
    const Node_140BC1F80* pNode = tPlayers.Find(nKey);
    const unsigned int nValue = pNode ? pNode->nValue : 0;
    char* pStrings = static_cast<char*>(sub_00000001405EE970());
    sub_0000000140BB0430(nullptr, nValue < 6 ? nValue : 6, false, pStrings + 0xC3AC0);
}
