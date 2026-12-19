#include <string.h>
// Grows an array of 0x20-byte protobuf messages to hold at least nRequired: allocates the new storage, copy-builds
// each message there (construct, then MergeFrom), destroys the old ones and frees the old storage when owned.
struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_00000001417CBD98[];   // 0x00000001417CBD98

struct Message_0000000141175800
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    unsigned int f_18;
    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};

struct IMessage_140C38D90
{
    virtual void Destroy(int nFlags);
};

struct Element_140C38D90
{
    const void* pVtbl;                          // 0x00
    void* p08;                                  // 0x08
    int n10;                                    // 0x10
    int n14;                                    // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
};

struct Array_140C38D90
{
    Element_140C38D90* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// 0x0000000140C38D90
void Array_140C38D90::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNext = (nCapacity >> 1) + nCapacity;
        if (nNext < nRequired)
            nNext = nRequired;
        nCapacity = nNext;

        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        Element_140C38D90* pFresh = (Element_140C38D90*)pfnAlloc(pAllocator, nNext * sizeof(Element_140C38D90), 16);

        Element_140C38D90* pSrc = pData;
        Element_140C38D90* pEnd = pData + nCount;
        Element_140C38D90* pDest = pFresh;
        for (; pSrc != pEnd; ++pSrc, ++pDest)
        {
            pDest->pVtbl = g_00000001417CBD98;
            pDest->p08 = 0;
            pDest->n14 = 0;
            pDest->n18 = 0;
            memset(&pDest->n10, 0, sizeof(pDest->n10));
            ((Message_0000000141175800*)pDest)->MergeFrom(*(const Message_0000000141175800*)pSrc);
        }
        Element_140C38D90* pLast = pData + nCount;
        Element_140C38D90* p = pData;
        for (; p != pLast; ++p)
            ((IMessage_140C38D90*)p)->Destroy(0);
        if (!bNotOwned)
        {
            Element_140C38D90* pOld = pData;
            IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
            pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
        }
        pData = pFresh;
        bNotOwned = 0;
    }
}
