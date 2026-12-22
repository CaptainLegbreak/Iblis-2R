// 0x0000000140A09AA0  blend weight (1.0 = 0x10000) of a set of values against their targets: 0 when any value is
// unset or out of range, otherwise each value scales the weight by how far it lies toward its target
struct Values_140A09AA0
{
    unsigned int nCount;        // 0x00
    char pad04[0xC];
    int* pValues;               // 0x10
};

int sub_00000001409D57E0(int nBase, int nAmount, int nLevel);   // 0x00000001409D57E0

// 0x0000000140A09AA0
int sub_0000000140A09AA0(Values_140A09AA0* pValues, unsigned short nFlags, const int* pTargets, const int* pLow, const int* pHigh)
{
    int nWeight = 0x10000;
    for (unsigned int i = 0; i < pValues->nCount; ++i)
    {
        int nTarget = pTargets[i];
        if (nTarget == 0)
            continue;
        int nValue = pValues->pValues[i];
        if (nValue == 0)
            return 0;
        if (nValue == nTarget)
            continue;
        if (nFlags & 0x4000)
        {
            int nLow = pLow[i];
            if (nValue < nLow)
                return 0;
            int nHigh = pHigh[i];
            if (nValue > nHigh)
                return 0;
            if (nValue < nTarget)
                nWeight = sub_00000001409D57E0(nWeight, nValue - nLow, nTarget - nLow);
            else
                nWeight = sub_00000001409D57E0(nWeight, nHigh - nValue, nHigh - nTarget);
        }
        else
        {
            if (nValue < (nTarget > 0 ? 0 : nTarget))
                return 0;
            if (nValue > (nTarget < 0 ? 0 : nTarget))
                return 0;
            nWeight = sub_00000001409D57E0(nWeight, nValue, nTarget);
        }
    }
    return nWeight;
}
