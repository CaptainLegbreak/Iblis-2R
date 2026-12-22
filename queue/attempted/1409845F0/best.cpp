struct Table_140984890;
struct Slice_140984890
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
};
Slice_140984890* sub_0000000140984890(Table_140984890* pTable, Slice_140984890* pOut, unsigned int nIndex);   // 0x0000000140984890

struct Owner;
bool sub_0000000140984950(Owner* self, int first, int second, int third);   // 0x0000000140984950

extern int g_0000000141D38140;   // 0x0000000141D38140
extern int g_0000000141E53590;   // 0x0000000141E53590
extern void* g_00000001419ADDE0;   // 0x00000001419ADDE0

struct Channel_1409845F0
{
    char a00[0x14];
    int nId;                    // 0x14
};

struct Layout_1409845F0
{
    char a00[0x28];
    Channel_1409845F0* pChannels;   // 0x28
    unsigned int nChannels;         // 0x30
};

// The index of the channel with this id; the default channel when the id is 0 or not found.
inline unsigned int FindChannel_1409845F0(const Layout_1409845F0* pLayout, int nId)
{
    if (nId)
    {
        for (unsigned int i = 0; i < pLayout->nChannels; ++i)
        {
            if (nId == pLayout->pChannels[i].nId)
                return i;
        }
    }
    return g_0000000141D38140;
}

struct Pair_1409845F0
{
    int nFirst;                 // 0x00
    int nSecond;                // 0x04
};

// A strided view: nCount elements nStride bytes apart.
struct Stream_1409845F0
{
    char* pData;                // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nStride;       // 0x0C
};

struct Context_1409845F0
{
    char a00[0xA8];
    Layout_1409845F0** ppLayout;    // 0xA8
};

// For every input pair, writes 1 when the owner at +0xC0 of the shared config has no record of (pair, value of the
// selected channel), else 0.
// 0x00000001409845F0
void sub_00000001409845F0(Stream_1409845F0* pResults, const Stream_1409845F0* pPairs, Context_1409845F0* pContext)
{
    const int nId = g_0000000141E53590;
    void* pConfig = g_00000001419ADDE0;
    Layout_1409845F0** ppLayout = pContext->ppLayout;
    const unsigned int nChannel = FindChannel_1409845F0(*ppLayout, nId);
    Slice_140984890 tValues;
    sub_0000000140984890(reinterpret_cast<Table_140984890*>(ppLayout), &tValues, nChannel);
    for (unsigned int i = 0; i < pPairs->nCount; ++i)
    {
        const Pair_1409845F0* pPair = reinterpret_cast<const Pair_1409845F0*>(pPairs->pData + i * pPairs->nStride);
        const int nValue = *reinterpret_cast<const int*>(tValues.pData + i * tValues.nStride);
        const bool bKnown = sub_0000000140984950(reinterpret_cast<Owner*>(static_cast<char*>(pConfig) + 0xC0),
                                                  pPair->nSecond, pPair->nFirst, nValue);
        *reinterpret_cast<int*>(pResults->pData + i * pResults->nStride) = !bKnown;
    }
}
