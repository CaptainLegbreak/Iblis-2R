extern "C" void* memcpy(void* pTo, const void* pFrom, unsigned long long nSize);
void sub_0000000140805FC0(void* pTo, const void* pFrom, unsigned int nCount, unsigned int nStride);   // 0x0000000140805FC0

struct Mask_140EF17D0
{
    const unsigned char* pFlags;            // 0x00
    unsigned int nFlags;                    // 0x08
    unsigned int nSet;                      // 0x0C
};

// Copies elements, packing out the ones whose flag is clear; a stride of its own goes to 0x140805FC0.
// 0x0000000140EF17D0
void sub_0000000140EF17D0(unsigned char* pTo, unsigned int nElement, unsigned int nCount, const unsigned char* pFrom, unsigned int nStride, unsigned int nSource, const Mask_140EF17D0* pMask)
{
    if (nSource == 0)
        return;
    if (nStride == 0)
    {
        sub_0000000140805FC0(pTo, pFrom, nCount, nElement);
        return;
    }
    if (nCount < nSource && pMask->pFlags && pMask->nFlags && pMask->nSet)
    {
        const unsigned char* pFlag = pMask->pFlags;
        if (nElement == nStride)
        {
            unsigned int i = 0;
            while (i < nSource)
            {
                while (i < nSource && !*pFlag)
                {
                    ++i;
                    ++pFlag;
                }
                if (i == nSource)
                    break;
                unsigned int nFirst = i;
                while (i < nSource && *pFlag)
                {
                    ++i;
                    ++pFlag;
                }
                unsigned int nRun = nCount < i - nFirst ? nCount : i - nFirst;
                unsigned int nBytes = nRun * nElement;
                memcpy(pTo, pFrom + nStride * nFirst, nBytes);
                pTo += nBytes;
                nCount -= nRun;
            }
        }
    }
    else if (nElement == nStride)
        memcpy(pTo, pFrom, nElement * nCount);
}
