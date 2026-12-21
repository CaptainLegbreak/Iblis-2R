extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Array_00000001407FD010
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

void sub_00000001407ECC80(Array_00000001407FD010* pArray);   // 0x00000001407ECC80
// iblis: differs the same small-buffer array, seen through the header view that 0x1407FD010 also uses

struct RefCounted_1407ECCF0
{
    virtual void Unused0();
    virtual void Destroy();
    long nRefs;   // 0x08
};

struct Element_1407ECCF0
{
    RefCounted_1407ECCF0* pObject;   // 0x00
    void* pExtra;   // 0x08
};

inline void Shrink_1407ECCF0(Element_1407ECCF0* pData, int nNewCount, unsigned int nOldCount)
{
    long long nDelta = nNewCount - (int)nOldCount;
    if (nDelta < 0)
    {
        Element_1407ECCF0* pElement = pData + nOldCount + nDelta;
        for (long long i = nDelta; i; ++i, ++pElement)
        {
            RefCounted_1407ECCF0* pObject = pElement->pObject;
            if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
                pObject->Destroy();
        }
    }
}

// Releases every element's reference, then empties the array.
// 0x00000001407ECCF0
void sub_00000001407ECCF0(Array_00000001407FD010* pArray)
{
    if (pArray->Data())
    {
        unsigned int nCount = pArray->nHeader & 0x7FFFFFFF;
        Shrink_1407ECCF0((Element_1407ECCF0*)pArray->Data(), 0, nCount);
    }
    sub_00000001407ECC80(pArray);
}
