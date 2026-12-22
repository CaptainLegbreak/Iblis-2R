// 0x0000000140A09AA0  blend weight (1.0 = 0x10000) of a set of values against their targets: 0 when any value is
// unset or out of range, otherwise each value scales the weight by how far it lies toward its target
// One element of an array named by its base and index.
struct ElementRef_140A09AA0
{
    const int* pBase;
    unsigned int nIndex;
};

// non-original: the pair only settles which of the two range pointers the compiler ranks first
static __forceinline const int& ElementAt(const int* pBase, unsigned int nIndex)
{
    ElementRef_140A09AA0 tRef;
    tRef.pBase = pBase;
    tRef.nIndex = nIndex;
    const ElementRef_140A09AA0& r = tRef;
    return r.pBase[r.nIndex];
}

struct Values_140A09AA0
{
    unsigned int nCount;        // 0x00
    char pad04[0xC];
    int* pValues;               // 0x10
};

signed long sub_00000001409D57E0(signed long nBase, signed long nAmount, signed long nLevel);   // 0x00000001409D57E0

// 0x0000000140A09AA0
int sub_0000000140A09AA0(Values_140A09AA0* pValues, unsigned short nFlags, const int* pTargets, const int* pLow, const int* pHigh)
{
    const unsigned int nCount = pValues->nCount;
    int nWeight = 0x10000;
    unsigned int i = 0;
    while (i < nCount)
    {
        const int nTarget = pTargets[i];
        if (nTarget != 0)
        {
            const int nValue = pValues->pValues[i];
            if (nValue == 0)
                return 0;
            if (nValue != nTarget)
            {
            if (!(nFlags & 0x4000))
            {
                if (nValue < (nTarget <= 0 ? nTarget : 0) || nValue > (nTarget >= 0 ? nTarget : 0))
                    return 0;
                nWeight = sub_00000001409D57E0(nWeight, nValue, nTarget);
            }
            else
            {
                if (nValue < pLow[i] || nValue > ElementAt(pHigh, i))
                    return 0;
                if (nValue < nTarget)
                    nWeight = sub_00000001409D57E0(nWeight, nValue - pLow[i], nTarget - pLow[i]);
                else
                    nWeight = sub_00000001409D57E0(nWeight, pHigh[i] - nValue, pHigh[i] - nTarget);
            }
            }
        }
        ++i;
        if (!(i < nCount))
            return nWeight;
    }
    return nWeight;
}
