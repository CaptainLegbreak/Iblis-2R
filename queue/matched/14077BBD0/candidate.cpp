// Destroys a small-buffer array of reference-counted pointers: drops one reference from each element, destroying
// the objects whose count reaches zero, then empties the array.
struct SmallArray_000000014077BB60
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
void sub_000000014077BB60(SmallArray_000000014077BB60* pArray);   // 0x000000014077BB60

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCounted_14077BBD0
{
    virtual void vfunc0();
    virtual void Destroy();            // +0x08
    long nRefs;                        // 0x08
};

struct Element_14077BBD0
{
    RefCounted_14077BBD0* pObject;     // 0x00
    void* pUnknown08;

    ~Element_14077BBD0()
    {
        RefCounted_14077BBD0* p = pObject;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

// 0x000000014077BBD0
void sub_000000014077BBD0(SmallArray_000000014077BB60* pArray, int nUnused)
{
    if (pArray->Data())
    {
        int& nCount = *(int*)&nUnused; nCount = pArray->nBits & 0x7FFFFFFF;
        Element_14077BBD0* pEnd = (Element_14077BBD0*)pArray->Data() + nCount;
        for (long long i = -nCount; i < 0; ++i)
            pEnd[i].~Element_14077BBD0();
    }
    sub_000000014077BB60(pArray);
}
