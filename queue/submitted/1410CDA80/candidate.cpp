struct UIntArray_1410CDA80
{
    unsigned int* pData;                    // 0x00
    unsigned int nCount;                    // 0x08
};

// 0x00000001410CDA80
unsigned int sub_00000001410CDA80(UIntArray_1410CDA80* pSource, UIntArray_1410CDA80* pTarget, int nBit)
{
    unsigned int nFound = 0;
    const unsigned int nMask = 1 << (nBit + 24);
    for (unsigned int i = 0; i < pSource->nCount; ++i)
    {
        const unsigned int nValue = pSource->pData[i];
        if (nValue & nMask)
            pTarget->pData[nFound++] = nValue;
    }
    return nFound;
}
