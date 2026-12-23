struct sub_0000000140823E40_Pipe;
void* sub_00000001400A9B80();   // 0x00000001400A9B80
// iblis: differs only passed on to 0x140823E40 here, so the setting type is not needed
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs the caller tests the int it returns
struct Flag_1400A3BB0
{
    char unk0x00[0x10];
    unsigned char* pValue;                      // 0x10
};

struct Node_1400A3BB0
{
    Node_1400A3BB0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Flag_1400A3BB0* pEntry;                     // 0x10
};

struct Map_1400A3BB0
{
    unsigned long long nBuckets;                // 0x00
    Node_1400A3BB0** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1400A3BB0* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_1400A3BB0** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1400A3BB0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

namespace
{
// The verified lookup, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// Looks the key up in the hash map and returns the byte its entry points at, or 0 when absent.
// 0x00000001400A3BB0
__declspec(noinline) unsigned char sub_00000001400A3BB0(const Map_1400A3BB0* pMap, unsigned long long nKey)
{
    Node_1400A3BB0* pNode = pMap->Find(nKey);
    if (!pNode)
        return 0;
    return *pNode->pEntry->pValue;
}
}

struct Settings_077F30
{
    char aUnk00[0x5C];
    unsigned char nMode;   // 0x5C
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
// iblis: differs only the mode byte at 0x5C is read here
extern void* g_0000000141EF6918;   // 0x0000000141EF6918

// 0x000000014014E2A0
int sub_000000014014E2A0()
{
    bool bReady = sub_0000000140823E40(static_cast<sub_0000000140823E40_Pipe*>(sub_00000001400A9B80())) != 0;
    Settings_077F30* pState = g_0000000141E11688;
    if (pState && pState->nMode == 1)
        return 0;
    if (!sub_00000001400A3BB0(static_cast<const Map_1400A3BB0*>(g_0000000141EF6918), 0xF2D7CF8E9CC08212ull) || !bReady)
        return 0;
    return 0x10;
}
