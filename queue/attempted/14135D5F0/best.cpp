// MS STL vector<unsigned char>::push_back over the engine allocator: stores in place, or grows by half (the new element
// first, then the old elements around it) and frees the old block.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

void* sub_00000001407C3B00(unsigned long long);            // 0x00000001407C3B00
void sub_00000001407C3A90(void*, unsigned long long);      // 0x00000001407C3A90
[[noreturn]] void sub_00000001401B4B70();                  // 0x00000001401B4B70
// iblis: differs the verified body throws the vector-too-long length error and never returns; the original ends this arm with int3

struct Vector_14135D5F0
{
    unsigned char* pFirst;
    unsigned char* pLast;
    unsigned char* pEnd;

    void push_back(const unsigned char& pValue);
    unsigned char* EmplaceReallocate(unsigned char* pWhere, const unsigned char& pValue);
    void ChangeArray(unsigned char* const pNew, const unsigned long long nNewSize, const unsigned long long nNewCapacity)
    {
        unsigned char*& rFirst = pFirst;
        unsigned char*& rLast = pLast;
        unsigned char*& rEnd = pEnd;
        if (rFirst)
            sub_00000001407C3A90(rFirst, (rEnd - rFirst) * sizeof(unsigned char));
        rFirst = pNew;
        rLast = pNew + nNewSize;
        rEnd = pNew + nNewCapacity;
    }
};

inline unsigned char* Allocate_14135D5F0(unsigned long long nCount)
{
    return (unsigned char*)sub_00000001407C3B00(nCount * sizeof(unsigned char));
}

inline unsigned char* Vector_14135D5F0::EmplaceReallocate(unsigned char* pWhere, const unsigned char& pValue)
{
    const unsigned long long nMax = 0x7fffffffffffffffull;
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
    unsigned char* pNew = Allocate_14135D5F0(nNewCapacity);
    unsigned char* pConstructed = pNew + nWhere;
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

// 0x000000014135D5F0
void Vector_14135D5F0::push_back(const unsigned char& pValue)
{
    if (pLast != pEnd)
    {
        *pLast = pValue;
        ++pLast;
        return;
    }
    EmplaceReallocate(pLast, pValue);
}
