// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140DB0E30
{

// Adds nDelta to bucket nIndex of a two-level counter. Indices under the limit also add to the coarse counters: the
// odd 16-bit half-group first, then every 32-bit pair from the group onwards. Others add to the overflow counter.
union Coarse_140DB0E30
{
    unsigned short aWords[16];
    unsigned int aPairs[8];
};
struct Counter_140DB0E30
{
    Coarse_140DB0E30 tCoarse;                   // 0x00 (aWords[15] is the overflow counter)
    char aUnk20[0x4];
    unsigned short nLimit;                      // 0x24
    unsigned char nShift;                       // 0x26
    char aUnk27[0x19];
    unsigned short aCounts[1];                  // 0x40
};

// 0x0000000140DB0E30
static __declspec(noinline) void sub_0000000140DB0E30(Counter_140DB0E30* pCounter, unsigned int nIndex, int nDelta)
{
    if (nIndex >= pCounter->nLimit)
    {
        pCounter->tCoarse.aWords[15] += nDelta;
        pCounter->aCounts[nIndex] += nDelta;
        return;
    }
    unsigned int nGroup = nIndex >> pCounter->nShift;
    if (nGroup & 1)
    {
        pCounter->tCoarse.aWords[nGroup] += nDelta;
        ++nGroup;
    }
    switch (nGroup >> 1)
    {
    case 0: pCounter->tCoarse.aPairs[0] += nDelta;
    case 1: pCounter->tCoarse.aPairs[1] += nDelta;
    case 2: pCounter->tCoarse.aPairs[2] += nDelta;
    case 3: pCounter->tCoarse.aPairs[3] += nDelta;
    case 4: pCounter->tCoarse.aPairs[4] += nDelta;
    case 5: pCounter->tCoarse.aPairs[5] += nDelta;
    case 6: pCounter->tCoarse.aPairs[6] += nDelta;
    case 7: pCounter->tCoarse.aPairs[7] += nDelta;
    }
    pCounter->aCounts[nIndex] += nDelta;
}

template<class A0, class A1, class A2> __forceinline void Call(A0&& a0, A1&& a1, A2&& a2)
{
    sub_0000000140DB0E30((Counter_140DB0E30*)a0, (unsigned int)a1, (int)a2);
}
}
union Coarse_140DB0E30
{
    unsigned short aWords[16];
    unsigned int aPairs[8];
};
struct Counter_140DB0E30
{
    Coarse_140DB0E30 tCoarse;                   // 0x00 (aWords[15] is the overflow counter)
    unsigned short nLast;                       // 0x20: the last symbol handed out
    char aUnk22[0x2];
    unsigned short nLimit;                      // 0x24
    unsigned char nShift;                       // 0x26
    char aUnk27[0x5];
    unsigned short nCapacity;                   // 0x2C
    char aUnk2E[0x2];
    unsigned short* pSymbols;                   // 0x30
    char aUnk38[0x8];
    unsigned short aCounts[1];                  // 0x40
};

struct Decoder_140DB1670
{
    char pad00[0x18];
    unsigned int nHigh;                         // 0x18
    unsigned int nLow;                          // 0x1C
    unsigned int nCode;                         // 0x20
};

void sub_0000000140DB1390(Counter_140DB0E30* pCounter);   // 0x0000000140DB1390
unsigned int sub_0000000140DB0F50(Counter_140DB0E30* pCounter, int nCount, unsigned int* pFirst);   // 0x0000000140DB0F50
void sub_0000000140DB0B10(Decoder_140DB1670* pDecoder, unsigned int nFirst, unsigned int nCount, unsigned int nTotal);   // 0x0000000140DB0B10
static __forceinline void Ask_sub_0000000140DB0E30(Counter_140DB0E30* a0, unsigned int a1, int a2) { ::Known_140DB0E30::Call(a0, a1, a2); }

inline int Count_140DB1670(const Decoder_140DB1670* pDecoder, unsigned short nTotal)
{
    return (int)(((long long)(pDecoder->nCode - pDecoder->nLow + 1) * nTotal - 1) / (long long)(pDecoder->nHigh - pDecoder->nLow + 1));
}

// Reads one symbol from the arithmetic coder with an adaptive model. Symbol 0 stands for one not met before, which gets
// the next free place in the model; what comes back then is the address of that place, for the caller to fill in.
// 0x0000000140DB1670
unsigned long long sub_0000000140DB1670(Counter_140DB0E30* pCounter, Decoder_140DB1670* pDecoder)
{
    if (pCounter->tCoarse.aWords[15] >= 0x4000)
        sub_0000000140DB1390(pCounter);
    unsigned int nFirst;
    unsigned int nSlot = sub_0000000140DB0F50(pCounter, Count_140DB1670(pDecoder, pCounter->tCoarse.aWords[15]), &nFirst);
    unsigned short nCount = pCounter->aCounts[nSlot];
    sub_0000000140DB0B10(pDecoder, nFirst, nCount, pCounter->tCoarse.aWords[15] - 1);
    pCounter->aCounts[nSlot] = nCount + 1;
    if (nSlot == 0)
    {
        ++pCounter->nLast;
        Ask_sub_0000000140DB0E30(pCounter, pCounter->nLast, 0x20002);
        if (pCounter->nLast == pCounter->nCapacity)
        {
            const unsigned int nDelta = -pCounter->aCounts[0];
            Ask_sub_0000000140DB0E30(pCounter, 0, (nDelta - 1) << 16 | (unsigned short)nDelta);
        }
        return (unsigned long long)&pCounter->pSymbols[pCounter->nLast];
    }
    return pCounter->pSymbols[nSlot];
}
