struct IAllocator_1404CEF10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct AllocatorVtbl_1404CEF10
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_1404CEF10* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_1404CEF10* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Node_1406963B0;

// An array of nodes whose storage may be fixed (top capacity bit set).
struct Array_1406963B0
{
    Node_1406963B0* pData;                      // 0x00
    unsigned long long nSize;                   // 0x08
    union
    {
        long long nWord;                        // 0x10
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };

    Array_1406963B0(Array_1406963B0&& tOther);
};

// A tree node: a key and its children.
struct Node_1406963B0
{
    int nKey;                                   // 0x00
    Array_1406963B0 tChildren;                  // 0x08

    Node_1406963B0(Node_1406963B0&& tOther);
};

// Takes the other array's storage when it is on the heap, else moves its nodes one by one into new storage.
__forceinline Array_1406963B0::Array_1406963B0(Array_1406963B0&& tOther)
{
    pData = nullptr;
    nSize = 0;
    nWord = 0;
    Node_1406963B0* pFirst = tOther.pData;
    if (tOther.nWord >= 0)
    {
        pData = pFirst;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
        tOther.nCapacity = 0;
        tOther.pData = nullptr;
        tOther.nSize = 0;
    }
    else
    {
        Node_1406963B0* pLast = pFirst + tOther.nSize;
        unsigned long long nCount = pLast - pFirst;
        IAllocator_1404CEF10* pAllocator = sub_000000014066C7B0();
        void* (*pfnAllocate)(IAllocator_1404CEF10*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_1404CEF10**)pAllocator)->pfnAllocate;
        pData = (Node_1406963B0*)pfnAllocate(pAllocator, nCount * sizeof(Node_1406963B0), 8);
        nWord = (long long)(nCount & 0x7FFFFFFFFFFFFFFFull);
        Node_1406963B0* pTo = pData;
        for (; pFirst != pLast; ++pFirst, ++pTo)
            pTo->Node_1406963B0::Node_1406963B0((Node_1406963B0&&)*pFirst);
        nSize = nCount;
    }
}

// Move constructor.
// 0x00000001406963B0
Node_1406963B0::Node_1406963B0(Node_1406963B0&& tOther)
    : nKey(tOther.nKey), tChildren((Array_1406963B0&&)tOther.tChildren)
{
}
