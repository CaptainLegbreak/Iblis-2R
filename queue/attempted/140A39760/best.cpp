// non-original: a loop that vanishes; it only makes the optimizer go round once more, which decides registers and operand order.
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
extern "C" void* __cdecl memmove(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memmove)

struct PodArray_140A39760
{
    void** pData;                  // 0x00
    unsigned long long nCount;     // 0x08
};

inline void** Erase_140A39760(PodArray_140A39760* pArray, void** pFirst, void** pLast)
{
    if (pFirst != pLast)
    {
        void** pEnd = pArray->pData + pArray->nCount;
        unsigned long long nTail = pEnd - pLast;
        memmove(pFirst, pLast, nTail * sizeof(void*));
        pArray->nCount = (pFirst + nTail) - pArray->pData;
    }
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
    return pFirst;
}

// Empties a POD pointer array by erasing its whole range in place.
// 0x0000000140A39760
void sub_0000000140A39760(PodArray_140A39760* pArray)
{
    if (pArray->nCount)
        Erase_140A39760(pArray, pArray->pData, pArray->pData + pArray->nCount);
}
