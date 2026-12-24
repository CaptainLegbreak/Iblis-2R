// 0x0000000140ECD090  lane 2r-djd1
// Copy-assigns an array of 32-bit values: empties this array, then (unless the source is the same storage or empty)
// grows the storage when needed and copies the source elements.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Array_140ECD090
{
    unsigned int* pData;                        // 0x00
    unsigned int nCount;                        // 0x08
    unsigned int nCapacity;                     // 0x0C
};

bool sub_00000001407736C0(Array_140ECD090* pArray, unsigned int nRequired);   // 0x00000001407736C0

// 0x0000000140ECD090
void sub_0000000140ECD090(Array_140ECD090* pThis, const Array_140ECD090* pOther)
{
    unsigned int* pData = pThis->pData;
    if (pOther->pData == pData)
        return;
    pThis->nCount = 0;
    if (!pOther->pData)
        return;
    unsigned int nCount = pOther->nCount;
    if (!nCount)
        return;
    if (nCount > pThis->nCapacity)
    {
        if (!sub_00000001407736C0(pThis, nCount))
            return;
        pData = pThis->pData;
    }
    pThis->nCount = nCount;
    memcpy(pData, pOther->pData, (unsigned long long)nCount * 4);
}
