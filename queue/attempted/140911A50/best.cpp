struct Table_140911CF0;
struct Slice_140911CF0
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
};
Slice_140911CF0* sub_0000000140911CF0(Table_140911CF0* pTable, Slice_140911CF0* pOut, unsigned int nIndex);   // 0x0000000140911CF0

struct Owner;
bool sub_0000000140911DB0(Owner* self, int first, int second, int third);   // 0x0000000140911DB0

extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern int g_0000000141D642E0;   // 0x0000000141D642E0
extern void* g_00000001418BE870;   // 0x00000001418BE870

struct Channel_140911A50
{
    char a00[0x14];
    int nId;                    // 0x14
};

struct Layout_140911A50
{
    char a00[0x28];
    Channel_140911A50* pChannels;   // 0x28
    unsigned int nChannels;         // 0x30
};

// The index of the channel with this id; the default channel when the id is 0 or not found.
inline unsigned int FindChannel_140911A50(const Layout_140911A50* pLayout, int nId)
{
    if (nId)
    {
        for (unsigned int i = 0; i < pLayout->nChannels; ++i)
        {
            if (nId == pLayout->pChannels[i].nId)
                return i;
        }
    }
    return g_0000000141C48F60;
}

struct Pair_140911A50
{
    int nFirst;                 // 0x00
    int nSecond;                // 0x04
};

// A strided view: nCount elements nStride bytes apart.
struct Stream_140911A50
{
    char* pData;                // 0x00
    unsigned int nCount;        // 0x08
    unsigned int nStride;       // 0x0C
};

struct Context_140911A50
{
    char a00[0xA8];
    Layout_140911A50** ppLayout;    // 0xA8
};

// For every input pair, writes 1 when the owner at +0xC0 of the shared config has no record of (pair, value of the
// selected channel), else 0.
// 0x0000000140911A50
void sub_0000000140911A50(Stream_140911A50* pResults, const Stream_140911A50* pPairs, Context_140911A50* pContext)
{
    const int nId = g_0000000141D642E0;
    void* pConfig = g_00000001418BE870;
    Layout_140911A50** ppLayout = pContext->ppLayout;
    const unsigned int nChannel = FindChannel_140911A50(*ppLayout, nId);
    Slice_140911CF0 tValues;
    sub_0000000140911CF0(reinterpret_cast<Table_140911CF0*>(ppLayout), &tValues, nChannel);
    for (unsigned int i = 0; i < pPairs->nCount; ++i)
    {
        const Pair_140911A50* pPair = reinterpret_cast<const Pair_140911A50*>(pPairs->pData + i * pPairs->nStride);
        const int nValue = *reinterpret_cast<const int*>(tValues.pData + i * tValues.nStride);
        const bool bKnown = sub_0000000140911DB0(reinterpret_cast<Owner*>(static_cast<char*>(pConfig) + 0xC0),
                                                  pPair->nSecond, pPair->nFirst, nValue);
        *reinterpret_cast<int*>(pResults->pData + i * pResults->nStride) = !bKnown;
    }
}
