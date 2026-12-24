// MS STL vector<T*>::push_back over the engine allocator: stores in place, or grows by half (the new element
// first, then the old elements around it) and frees the old block.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

void* sub_0000000140752F30(unsigned long long);            // 0x0000000140752F30
void sub_0000000140752EC0(void*, unsigned long long);      // 0x0000000140752EC0
[[noreturn]] void sub_0000000140177220();                  // 0x0000000140177220
// iblis: differs the verified body throws the vector-too-long length error and never returns; the original ends this arm with int3
[[noreturn]] void sub_0000000140751550();                  // 0x0000000140751550

struct Vector_1413BBF10
{
    unsigned int* pFirst;
    unsigned int* pLast;
    unsigned int* pEnd;

    void push_back(unsigned int const& pValue);
    unsigned int* EmplaceReallocate(unsigned int* pWhere, unsigned int const& pValue);
    void ChangeArray(unsigned int* const pNew, const unsigned long long nNewSize, const unsigned long long nNewCapacity)
    {
        unsigned int*& rFirst = pFirst;
        unsigned int*& rLast = pLast;
        unsigned int*& rEnd = pEnd;
        if (rFirst)
            sub_0000000140752EC0(rFirst, (rEnd - rFirst) * sizeof(unsigned int));
        rFirst = pNew;
        rLast = pNew + nNewSize;
        rEnd = pNew + nNewCapacity;
    }
};

inline unsigned int* Allocate_1413BBF10(unsigned long long nCount)
{
    if (nCount > 0x3fffffffffffffffull)
        sub_0000000140751550();
    return (unsigned int*)sub_0000000140752F30(nCount * sizeof(unsigned int));
}

inline unsigned int* Vector_1413BBF10::EmplaceReallocate(unsigned int* pWhere, unsigned int const& pValue)
{
    const unsigned long long nMax = 0x3fffffffffffffffull;
    const unsigned long long nWhere = pWhere - pFirst;
    const unsigned long long nOldSize = pLast - pFirst;
    if (nOldSize == nMax)
        sub_0000000140177220();
    const unsigned long long nNewSize = nOldSize + 1;
    const unsigned long long nOldCapacity = pEnd - pFirst;
    unsigned long long nNewCapacity;
    if (nOldCapacity > nMax - nOldCapacity / 2)
        nNewCapacity = nMax;
    else
    {
        nNewCapacity = nOldCapacity + nOldCapacity / 2;
        if (nNewCapacity < nNewSize)
            nNewCapacity = nNewSize;
    }
    unsigned int* pNew = Allocate_1413BBF10(nNewCapacity);
    unsigned int* pConstructed = pNew + nWhere;
    *pConstructed = pValue;
    if (pWhere == pLast)
        memcpy(pNew, pFirst, (char*)pLast - (char*)pFirst);
    else
    {
        memcpy(pNew, pFirst, (char*)pWhere - (char*)pFirst);
        memcpy(pConstructed + 1, pWhere, (char*)pLast - (char*)pWhere);
    }
    ChangeArray(pNew, nNewSize, nNewCapacity);
    return pConstructed;
}

// 0x00000001413BBF10
void Vector_1413BBF10::push_back(unsigned int const& pValue)
{
    if (pLast != pEnd)
    {
        *pLast = pValue;
        ++pLast;
        return;
    }
    EmplaceReallocate(pLast, pValue);
}
