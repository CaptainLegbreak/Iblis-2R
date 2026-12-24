#include <algorithm>

struct Buffer_140F9A0C0;
void sub_0000000140FA04B0(Buffer_140F9A0C0* pOut);   // 0x0000000140FA04B0

struct Id_140F9A660 { int nValue; };
struct Samplers_140F9A660
{
    void* pLayer;                           // 0x00
    void* pUnknown08;                       // 0x08
    Id_140F9A660* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18

    inline bool Find(unsigned int nSampler, Id_140F9A660* pId) const
    {
        if (!pLayer || !pUnknown08 || nSampler >= nCount)
            return false;
        *pId = pIds[nSampler];
        return true;
    }
};
bool sub_0000000140FA2F20(Buffer_140F9A0C0* pOut, const Samplers_140F9A660* pSamplers, void* pPositions, void* pRadii, int nArg5, int nMin, int nMax, int nUnused, Id_140F9A660 nId, void* pArg10);   // 0x0000000140FA2F20

// Fills pOut from the sampler's shape over the range between nFirst and nLast (never negative); clears it when there
// is no such sampler or the fill fails.
// 0x0000000140F9A660
void sub_0000000140F9A660(Buffer_140F9A0C0* pOut, const Samplers_140F9A660* pSamplers, void* pPositions, void* pRadii, int nArg5, int nFirst, int nLast, unsigned int nSampler, void* pArg10)
{
    Id_140F9A660 nId;
    if (pSamplers && pSamplers->Find(nSampler, &nId))
    {
        int nMin = nLast >= nFirst ? nFirst : nLast;
        nMin = std::max(nMin, 0);
        nFirst = nFirst <= nLast ? nLast : nFirst;
        int nMax = nFirst;
        nMax = std::max(nMax, 0);
        // Argument 7 is unused (LTCG drops the setup); what the caller passed there is not known.
        if (!sub_0000000140FA2F20(pOut, pSamplers, pPositions, pRadii, nArg5, nMin, nMax, 0, nId, pArg10))
            sub_0000000140FA04B0(pOut);
    }
    else
        sub_0000000140FA04B0(pOut);
}
