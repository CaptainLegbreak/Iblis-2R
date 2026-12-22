// MS STL vector<T*>::push_back over the engine allocator: stores in place, or grows by half (the new element
// first, then the old elements around it) and frees the old block.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

void* sub_00000001407C3B00(unsigned long long);            // 0x00000001407C3B00
void sub_00000001407C3A90(void*, unsigned long long);      // 0x00000001407C3A90
[[noreturn]] void sub_00000001401B4B70();                  // 0x00000001401B4B70
// iblis: differs the verified body throws the vector-too-long length error and never returns; the original ends this arm with int3
[[noreturn]] void sub_00000001407C2090();                  // 0x00000001407C2090

struct Vector_1413988A0
{
    void** pFirst;
    void** pLast;
    void** pEnd;

    void push_back(void* const& pValue);
    void** EmplaceReallocate(void** pWhere, void* const& pValue);
    void ChangeArray(void** const pNew, const unsigned long long nNewSize, const unsigned long long nNewCapacity)
    {
        void**& rFirst = pFirst;
        void**& rLast = pLast;
        void**& rEnd = pEnd;
        if (rFirst)
            sub_00000001407C3A90(rFirst, (rEnd - rFirst) * sizeof(void*));
        rFirst = pNew;
        rLast = pNew + nNewSize;
        rEnd = pNew + nNewCapacity;
    }
};

inline void** Allocate_1413988A0(unsigned long long nCount)
{
    if (nCount > 0x1fffffffffffffffull)
        sub_00000001407C2090();
    return (void**)sub_00000001407C3B00(nCount * sizeof(void*));
}

inline void** Vector_1413988A0::EmplaceReallocate(void** pWhere, void* const& pValue)
{
    const unsigned long long nMax = 0x1fffffffffffffffull;
    const unsigned long long nWhere = pWhere - pFirst;
    const unsigned long long nOldSize = pLast - pFirst;
    if (nOldSize == nMax)
        sub_00000001401B4B70();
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
    void** pNew = Allocate_1413988A0(nNewCapacity);
    void** pConstructed = pNew + nWhere;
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

// 0x00000001413988A0
void Vector_1413988A0::push_back(void* const& pValue)
{
    if (pLast != pEnd)
    {
        *pLast = pValue;
        ++pLast;
        return;
    }
    EmplaceReallocate(pLast, pValue);
}
