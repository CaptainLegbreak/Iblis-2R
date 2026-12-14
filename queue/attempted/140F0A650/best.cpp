// Destroys a small-buffer array of reference-counted pointers: drops one reference from each element, destroying
// the objects whose count reaches zero, then empties the array.
struct SmallArray_00000001407ECC80
{
    unsigned int nBits;   // bits 0-30: size, bit 31: storage is on the heap
    union
    {
        struct
        {
            void* pHeap;               // 0x08
            int nHeapCapacity;         // 0x10
        };
        long long aInline[1];          // 0x08
    };

    void* Data()
    {
        if (static_cast<int>(nBits) < 0)
            return pHeap;
        return reinterpret_cast<void*>((reinterpret_cast<unsigned long long>(this) + 0xF) & ~7ull);
    }
};
void sub_00000001407ECC80(SmallArray_00000001407ECC80* pArray);   // 0x00000001407ECC80

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCounted_140F0A650
{
    virtual void vfunc0();
    virtual void Destroy();            // +0x08
    long nRefs;                        // 0x08
};

// 0x0000000140F0A650
void sub_0000000140F0A650(SmallArray_00000001407ECC80* pArray)
{
    if (pArray->Data())
    {
        int nCount = pArray->nBits & 0x7FFFFFFF;
        RefCounted_140F0A650** ppEnd = (RefCounted_140F0A650**)pArray->Data() + nCount;
        for (long long i = -nCount; i < 0; ++i)
        {
            RefCounted_140F0A650* pItem = ppEnd[i];
            if (pItem && _InterlockedExchangeAdd(&pItem->nRefs, -1) == 1)
                pItem->Destroy();
        }
    }
    sub_00000001407ECC80(pArray);
}
