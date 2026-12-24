// non-original: a loop that vanishes; it only makes the optimizer go round once more, which decides registers and operand order.
extern "C" void* __cdecl memmove(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memmove)

struct Slots_1409C6A70
{
    void** pData;                  // 0x00
    unsigned long long nCount;     // 0x08
};

inline void** Erase_1409C6A70(Slots_1409C6A70* pArray, void** pFirst, void** pLast)
{
    if (pFirst != pLast)
    {
        void** pEnd = pArray->pData + pArray->nCount;
        unsigned long long nTail = pEnd - pLast;
        memmove(pFirst, pLast, nTail * sizeof(void*));
        pArray->nCount = (pFirst + nTail) - pArray->pData;
    }
            int nTimes = 1; int& nOnce = nTimes; for (; nOnce; --nOnce) {}   // non-original, no code: an empty loop, which changes how the optimizer goes round
    return pFirst;
}

// Empties a POD pointer array by erasing its whole range in place.
// 0x00000001409C6A70
void sub_00000001409C6A70(Slots_1409C6A70* pArray)
{
    if (pArray->nCount)
        Erase_1409C6A70(pArray, pArray->pData, pArray->pData + pArray->nCount);
}
