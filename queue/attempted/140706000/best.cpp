struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct AllocatorVtbl_14053D7B0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_14053D7B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Node_140706000;

// An array of nodes whose storage may be fixed (top capacity bit set).
struct Array_140706000
{
    Node_140706000* pData;                      // 0x00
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

    Array_140706000(Array_140706000&& tOther);
};

// A tree node: a key and its children.
struct Node_140706000
{
    int nKey;                                   // 0x00
    Array_140706000 tChildren;                  // 0x08

    Node_140706000(Node_140706000&& tOther);
};

// Takes the other array's storage when it is on the heap, else moves its nodes one by one into new storage.
__forceinline Array_140706000::Array_140706000(Array_140706000&& tOther)
{
    pData = nullptr;
    nSize = 0;
    nWord = 0;
    Node_140706000* pFirst = tOther.pData;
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
        Node_140706000* pLast = pFirst + tOther.nSize;
        unsigned long long nCount = pLast - pFirst;
        IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
        void* (*pfnAllocate)(IAllocator_14053D7B0*, unsigned long long, unsigned long long) = (*(AllocatorVtbl_14053D7B0**)pAllocator)->pfnAllocate;
        pData = (Node_140706000*)pfnAllocate(pAllocator, nCount * sizeof(Node_140706000), 8);
        nWord = (long long)(nCount & 0x7FFFFFFFFFFFFFFFull);
        Node_140706000* pTo = pData;
        for (; pFirst != pLast; ++pFirst, ++pTo)
            pTo->Node_140706000::Node_140706000((Node_140706000&&)*pFirst);
        nSize = nCount;
    }
}

// Move constructor.
// 0x0000000140706000
Node_140706000::Node_140706000(Node_140706000&& tOther)
    : nKey(tOther.nKey), tChildren((Array_140706000&&)tOther.tChildren)
{
}
