#include <algorithm>

struct D2Buffer141022C80Strc;
void sub_0000000141022C80(D2Buffer141022C80Strc* pOut);   // 0x0000000141022C80

struct Id_14101E4B0 { int nValue; };
struct Samplers_14101E4B0
{
    void* pLayer;                           // 0x00
    void* pUnknown08;                       // 0x08
    Id_14101E4B0* pIds;                         // 0x10
    unsigned int nCount;                    // 0x18

    inline bool Find(unsigned int nSampler, Id_14101E4B0* pId) const
    {
        if (!pLayer || !pUnknown08 || nSampler >= nCount)
            return false;
        *pId = pIds[nSampler];
        return true;
    }
};
bool sub_0000000141025110(D2Buffer141022C80Strc* pOut, const Samplers_14101E4B0* pSamplers, void* pPositions, void* pRadii, int nArg5, int nMin, int nMax, int nUnused, Id_14101E4B0 nId, void* pArg10);   // 0x0000000141025110

// Fills pOut from the sampler's shape over the range between nFirst and nLast (never negative); clears it when there
// is no such sampler or the fill fails.
// 0x000000014101E4B0
void sub_000000014101E4B0(D2Buffer141022C80Strc* pOut, const Samplers_14101E4B0* pSamplers, void* pPositions, void* pRadii, int nArg5, int nFirst, int nLast, unsigned int nSampler, void* pArg10)
{
    Id_14101E4B0 nId;
    if (pSamplers && pSamplers->Find(nSampler, &nId))
    {
        int nMin = nLast >= nFirst ? nFirst : nLast;
        nMin = std::max(nMin, 0);
        nFirst = nFirst <= nLast ? nLast : nFirst;
        int nMax = nFirst;
        nMax = std::max(nMax, 0);
        // Argument 7 is unused (LTCG drops the setup); what the caller passed there is not known.
        if (!sub_0000000141025110(pOut, pSamplers, pPositions, pRadii, nArg5, nMin, nMax, 0, nId, pArg10))
            sub_0000000141022C80(pOut);
    }
    else
        sub_0000000141022C80(pOut);
}
