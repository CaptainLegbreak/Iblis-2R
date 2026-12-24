extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct AllocatorObject_140BEF560;
struct AllocatorVtbl_140BEF560
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_140BEF560* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_140BEF560* pThis, void* pMemory);
};
struct AllocatorObject_140BEF560
{
    AllocatorVtbl_140BEF560* pVtbl;
};
AllocatorObject_140BEF560* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's vtable is spelled out, as in the grow helpers' units

extern void* g_00000001416DE220[];   // 0x00000001416DE220

#pragma pack(push, 4)
// A generated message, seen through its fields: the copy constructor clears them and merges the source in.
struct Message_00000001410F2100
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    void* p14;                              // 0x14
    void* p1C;                              // 0x1C

    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100

    Message_00000001410F2100(const Message_00000001410F2100& from)
    {
        pVtbl = g_00000001416DE220;
        p08 = nullptr;
        p14 = nullptr;
        p1C = nullptr;
        memset(&n10, 0, sizeof(n10));
        MergeFrom(from);
    }
};
#pragma pack(pop)

struct String_14005CEA0;
struct String_1407496C0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x32];                       // 0x18

    String_1407496C0(String_1407496C0&& other);   // 0x00000001407496C0
};

struct Entry_140B9F340;
void sub_0000000140B9F340(Entry_140B9F340* pFirst, Entry_140B9F340* pLast);   // 0x0000000140B9F340

struct Element_140BEF560
{
    Message_00000001410F2100 tMessage;      // 0x00
    String_1407496C0 tName;                 // 0x28
    int n78;                                // 0x78
    bool b7C;                               // 0x7C
    long long n80;                          // 0x80
    long long n88;                          // 0x88
    bool b90;                               // 0x90
    long long n98;                          // 0x98
};

#include <new>

struct GrowArray_140BEF560
{
    Element_140BEF560* pData;                      // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

// Makes room for at least nMinimum entries: grows the capacity by half (at least to nMinimum), moves the entries into
// new storage, destroys the old ones and frees the old storage when the array owned it.
// 0x0000000140BEF560
void sub_0000000140BEF560(GrowArray_140BEF560* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
        if (nCapacity < nMinimum)
            nCapacity = nMinimum;
        pArray->nCapacity = nCapacity;
        AllocatorObject_140BEF560* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(AllocatorObject_140BEF560*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
        Element_140BEF560* pNew = (Element_140BEF560*)pfnAllocate(pAllocator, nCapacity * sizeof(Element_140BEF560), 8);
        Element_140BEF560* pOut = pNew;
        Element_140BEF560* pEnd = pArray->pData + pArray->nCount;
        for (Element_140BEF560* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            ::new (pOut) Element_140BEF560(static_cast<Element_140BEF560&&>(*pIn));
        sub_0000000140B9F340((Entry_140B9F340*)pArray->pData, (Entry_140B9F340*)(pArray->pData + pArray->nCount));
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            AllocatorObject_140BEF560* pFreeAllocator = sub_0000000140B3AC60();
            pFreeAllocator->pVtbl->pfnFree(pFreeAllocator, pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}
