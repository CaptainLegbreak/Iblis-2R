#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs slot 1 is the allocator's aligned allocate

extern const char g_00000001416B9A38[];   // 0x00000001416B9A38

struct Object_140C1A000
{
    const void* vtbl = g_00000001416B9A38;
    unsigned long long f08 = 0, f10 = 0, f18 = 0, f20 = 0, f28 = 0, f30 = 0, f38 = 0;
    unsigned short f40 = 0;
    unsigned char f42 = 0;
    char pad43;
    int f44 = 0;
    unsigned long long f48 = 0, f50 = 0, f58 = 0, f60 = 0, f68 = 0, f70 = 0, f78 = 0, f80 = 0, f88 = 0, f90 = 0, f98 = 0;
    int fa0 = 0;
    int gap;
    int fa8 = 0;
};

Object_140C1A000* sub_0000000140C1A000(Object_140C1A000* d, const Object_140C1A000* s);   // 0x0000000140C1A000
void sub_0000000140CF70E0(Object_140C1A000* pThis);   // 0x0000000140CF70E0
// iblis: differs the destructor takes the message as this unit's element type

struct TableArray_140C17050
{
    Object_140C1A000* pData;                        // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void* Allocate_140C17050(TableArray_140C17050* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAllocate(pAllocator, nCapacity * sizeof(Object_140C1A000), 16);
}

inline void Reserve_140C17050(TableArray_140C17050* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        Object_140C1A000* pNew = (Object_140C1A000*)Allocate_140C17050(pArray, nMinimum);
        Object_140C1A000* pOut = pNew;
        Object_140C1A000* pEnd = pArray->pData + pArray->nCount;
        for (Object_140C1A000* pIn = pArray->pData; pIn != pEnd; ++pOut, ++pIn)
            sub_0000000140C1A000(pOut, pIn);
        pEnd = pArray->pData + pArray->nCount;
        for (Object_140C1A000* pIn = pArray->pData; pIn != pEnd; ++pIn)
            sub_0000000140CF70E0(pIn);
        Object_140C1A000* pOld = pArray->pData;
        if (!pArray->bFlag)
            sub_0000000140B3AC60()->Free(pOld);
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}

inline void Destroy_140C17050(Object_140C1A000* pFirst, Object_140C1A000* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140CF70E0(pFirst);
}

inline void Erase_140C17050(TableArray_140C17050* pArray, Object_140C1A000* pFirst)
{
    Object_140C1A000* pLast = pArray->pData + pArray->nCount;
    if (pFirst != pLast)
    {
        Destroy_140C17050(pFirst, pLast);
        pArray->nCount = pFirst - pArray->pData;
    }
}

inline void Construct_140C17050(Object_140C1A000* pFirst, Object_140C1A000* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        new (pFirst) Object_140C1A000();
}

// Resizes the array of tables: destroys the surplus, or grows the storage and default-constructs the new ones.
// 0x0000000140C17050
void sub_0000000140C17050(TableArray_140C17050* pArray, unsigned long long nCount)
{
    if (nCount < pArray->nCount)
    {
        Erase_140C17050(pArray, pArray->pData + nCount);
    }
    else if (nCount > pArray->nCount)
    {
        Reserve_140C17050(pArray, nCount);
        Construct_140C17050(pArray->pData + pArray->nCount, pArray->pData + nCount);
        pArray->nCount = nCount;
    }
}
