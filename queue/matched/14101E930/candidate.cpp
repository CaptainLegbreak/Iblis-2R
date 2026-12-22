#include <algorithm>

struct Buffer_14101E390;
void sub_0000000141024780(Buffer_14101E390* pOut);   // 0x0000000141024780

struct Id_14101E930 { int nValue; };
struct Samplers_14101E930
{
    void* pLayer;                           // 0x00
    void* pUnknown08;                       // 0x08
    Id_14101E930* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18

    inline bool Find(unsigned int nSampler, Id_14101E930* pId) const
    {
        if (!pLayer || !pUnknown08 || nSampler >= nCount)
            return false;
        *pId = pIds[nSampler];
        return true;
    }
};
bool sub_00000001410271F0(Buffer_14101E390* pOut, const Samplers_14101E930* pSamplers, void* pPositions, void* pRadii, int nArg5, int nMin, int nMax, int nUnused, Id_14101E930 nId, void* pArg10);   // 0x00000001410271F0

// Fills pOut from the sampler's shape over the range between nFirst and nLast (never negative); clears it when there
// is no such sampler or the fill fails.
// 0x000000014101E930
void sub_000000014101E930(Buffer_14101E390* pOut, const Samplers_14101E930* pSamplers, void* pPositions, void* pRadii, int nArg5, int nFirst, int nLast, unsigned int nSampler, void* pArg10)
{
    Id_14101E930 nId;
    if (pSamplers && pSamplers->Find(nSampler, &nId))
    {
        int nMin = nLast >= nFirst ? nFirst : nLast;
        nMin = std::max(nMin, 0);
        nFirst = nFirst <= nLast ? nLast : nFirst;
        int nMax = nFirst;
        nMax = std::max(nMax, 0);
        // Argument 7 is unused (LTCG drops the setup); what the caller passed there is not known.
        if (!sub_00000001410271F0(pOut, pSamplers, pPositions, pRadii, nArg5, nMin, nMax, 0, nId, pArg10))
            sub_0000000141024780(pOut);
    }
    else
        sub_0000000141024780(pOut);
}
