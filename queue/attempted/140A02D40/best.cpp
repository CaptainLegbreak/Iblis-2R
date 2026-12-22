struct Mask_140A02D40
{
    unsigned int nBits;                     // 0x00
    unsigned char* pBits;                   // 0x08
    int n10;                                // 0x10
};

struct MaskArray_140A02D40
{
    unsigned int nCount;                    // 0x00
    Mask_140A02D40* pData;                  // 0x08
};

int sub_0000000140A02720(MaskArray_140A02D40* pArray, int nFirst, int nSecond, void* pContext);   // 0x0000000140A02720

struct Masks_140A02D40
{
    char pad00[0x10];
    unsigned int nCount;                    // 0x10
    Mask_140A02D40* pData;                  // 0x18
    MaskArray_140A02D40 tGroups;            // 0x20
};

inline bool Overlap_140A02D40(const Mask_140A02D40& a, const Mask_140A02D40& b)
{
    const unsigned char* pA = a.pBits;
    const unsigned char* pB = b.pBits;
    unsigned long long nBits = b.nBits;
    if (a.nBits < nBits)
        nBits = a.nBits;
    for (; nBits >= 8; nBits -= 8)
    {
        if (*pA & *pB)
            return true;
        ++pA;
        ++pB;
    }
    if (nBits && (*pB & *pA & ~(0xFF >> nBits)))
        return true;
    return false;
}

// 0x0000000140A02D40
int sub_0000000140A02D40(Masks_140A02D40* pMasks, int nValue, void* pContext)
{
    if (pMasks->nCount)
        (pMasks->pData + pMasks->nCount)[-1].n10 = nValue;
    MaskArray_140A02D40* pGroups = &pMasks->tGroups;
    int nResult = 0;
    for (int i = pGroups->nCount - 1; i > 0; --i)
    {
        for (int j = i - 1; j >= 0; --j)
        {
            if (Overlap_140A02D40(pGroups->pData[(unsigned)i], pGroups->pData[(unsigned)j]))
            {
                nResult = sub_0000000140A02720(pGroups, j, i, pContext);
                if (nResult)
                    return nResult;
                break;
            }
        }
    }
    return nResult;
}
