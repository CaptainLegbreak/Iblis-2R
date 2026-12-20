// A grow-on-demand array of 56-byte generated messages: resize to a given count.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void* (*AllocFn_140C93030)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140C93030 { void* pSlot0; AllocFn_140C93030 pfnAlloc; };

struct Message_0000000140D70DA0
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    void* f_18;
    void* f_20;
    void* f_28;
    void MergeFrom(const Message_0000000140D70DA0& from);   // 0x0000000140D70DA0
};

struct Message_140C953B0;
void sub_0000000140C953B0(Message_140C953B0* pFirst, Message_140C953B0* pLast);   // 0x0000000140C953B0

extern char g_00000001417A5050[];   // 0x00000001417A5050

// The generated message part: its vtable and fields; copying default-constructs and merges.
struct Body_140C93030
{
    const void* pVtbl;                 // 0x00
    void* pInternalMetadata;           // 0x08
    unsigned int nHasBits;             // 0x10
    int nCachedSize;                   // 0x14
    void* pField18;                    // 0x18
    void* pField20;                    // 0x20
    void* pField28;                    // 0x28

    Body_140C93030()
    {
        pVtbl = g_00000001417A5050;
        pInternalMetadata = nullptr;
        nCachedSize = 0;
        nHasBits = 0;
        pField18 = nullptr;
        pField20 = nullptr;
        pField28 = nullptr;
    }

    Body_140C93030(const Body_140C93030& tFrom)
    {
        pInternalMetadata = nullptr;
        pVtbl = g_00000001417A5050;
        nCachedSize = 0;
        nHasBits = 0;
        pField18 = nullptr;
        pField20 = nullptr;
        pField28 = nullptr;
        ((Message_0000000140D70DA0*)this)->MergeFrom(*(const Message_0000000140D70DA0*)&tFrom);
    }
};

// The message and a value kept beside it.
struct Element_140C93030
{
    Body_140C93030 tBody;              // 0x00
    int nValue;                        // 0x30
};

#include <new>

struct Array_140C93030
{
    Element_140C93030* pData;                // 0x00
    unsigned long long nSize;                // 0x08
    unsigned long long nCapacity : 63;       // 0x10
    unsigned long long bNotOwned : 1;
};

// Destroys [pFirst, pLast), the array's tail, and shrinks the count to match.
inline void Erase(Array_140C93030* pArray, Element_140C93030* pFirst, Element_140C93030* pLast)
{
    if (pFirst != pLast)
    {
        sub_0000000140C953B0((Message_140C953B0*)pFirst, (Message_140C953B0*)pLast);
        pArray->nSize = pFirst - pArray->pData;
    }
}

// Resizes the array to nCount elements, growing the storage by half when needed.
// 0x0000000140C93030
void sub_0000000140C93030(Array_140C93030* pArray, unsigned long long nCount)
{
    unsigned long long nSize = pArray->nSize;
    if (nCount < nSize)
    {
        Erase(pArray, pArray->pData + nCount, pArray->pData + pArray->nSize);
    }
    else if (nCount > nSize)
    {
        if (nCount > pArray->nCapacity)
        {
            unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
            if (nCapacity < nCount)
                nCapacity = nCount;
            pArray->nCapacity = nCapacity;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            AllocFn_140C93030 pfnAlloc = (*(AllocatorVtbl_140C93030**)pAllocator)->pfnAlloc;
            Element_140C93030* pNew = (Element_140C93030*)pfnAlloc(pAllocator, nCapacity * sizeof(Element_140C93030), 0x10);
            Element_140C93030* pOut = pNew;
            Element_140C93030* pOldEnd = pArray->pData + pArray->nSize;
            for (Element_140C93030* p = pArray->pData; p != pOldEnd; ++p, ++pOut)
                new (pOut) Element_140C93030(*p);
            sub_0000000140C953B0((Message_140C953B0*)pArray->pData, (Message_140C953B0*)(pArray->pData + pArray->nSize));
            if (!pArray->bNotOwned)
            {
                void* pMemory = pArray->pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pArray->pData = pNew;
            pArray->bNotOwned = 0;
        }
        Element_140C93030* pEnd = pArray->pData + nCount;
        for (Element_140C93030* p = pArray->pData + pArray->nSize; p != pEnd; ++p)
            new (p) Element_140C93030();
        pArray->nSize = nCount;
    }
}
