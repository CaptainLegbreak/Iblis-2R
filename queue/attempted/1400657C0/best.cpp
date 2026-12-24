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

extern char g_000000014165D1D0[];   // 0x000000014165D1D0

struct Table_140066050
{
    const void* pVtbl = g_000000014165D1D0;    // 0x00
    unsigned long long n08 = 0;                     // 0x08
    unsigned long long n10 = 0;                     // 0x10
    unsigned long long n18 = 0;                     // 0x18
    unsigned long long n20 = 0;                     // 0x20
    unsigned long long n28 = 0;                     // 0x28
    unsigned long long n30 = 0;                     // 0x30
    unsigned long long n38 = 0;                     // 0x38
    unsigned long long n40 = 0;                     // 0x40
    unsigned long long n48 = 0;                     // 0x48
    unsigned long long n50 = 0;                     // 0x50
    unsigned long long n58 = 0;                     // 0x58
    unsigned long long n60 = 0;                     // 0x60
    unsigned long long n68 = 0;                     // 0x68
    unsigned long long n70 = 0;                     // 0x70
    unsigned long long n78 = 0;                     // 0x78
    unsigned long long n80 = 0;                     // 0x80
    int n88 = 0;                               // 0x88
};

Table_140066050* sub_0000000140066050(Table_140066050* pTo, const Table_140066050* pFrom);   // 0x0000000140066050
void sub_00000001406AB010(Table_140066050* pMessage);   // 0x00000001406AB010
// iblis: differs the destructor takes the message as this unit's table type

struct TableArray_1400657C0
{
    Table_140066050* pData;                        // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void* Allocate_1400657C0(TableArray_1400657C0* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAllocate(pAllocator, nCapacity * sizeof(Table_140066050), 16);
}

inline void Reserve_1400657C0(TableArray_1400657C0* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        Table_140066050* pNew = (Table_140066050*)Allocate_1400657C0(pArray, nMinimum);
        Table_140066050* pOut = pNew;
        Table_140066050* pEnd = pArray->pData + pArray->nCount;
        for (Table_140066050* pIn = pArray->pData; pIn != pEnd; ++pOut, ++pIn)
            sub_0000000140066050(pOut, pIn);
        pEnd = pArray->pData + pArray->nCount;
        for (Table_140066050* pIn = pArray->pData; pIn != pEnd; ++pIn)
            sub_00000001406AB010(pIn);
        Table_140066050* pOld = pArray->pData;
        if (!pArray->bFlag)
            sub_0000000140B3AC60()->Free(pOld);
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}

inline void Destroy_1400657C0(Table_140066050* pFirst, Table_140066050* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_00000001406AB010(pFirst);
}

inline void Erase_1400657C0(TableArray_1400657C0* pArray, Table_140066050* pFirst)
{
    Table_140066050* pLast = pArray->pData + pArray->nCount;
    if (pFirst != pLast)
    {
        Destroy_1400657C0(pFirst, pLast);
        pArray->nCount = pFirst - pArray->pData;
    }
}

inline void Construct_1400657C0(Table_140066050* pFirst, Table_140066050* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        new (pFirst) Table_140066050();
}

// Resizes the array of tables: destroys the surplus, or grows the storage and default-constructs the new ones.
// 0x00000001400657C0
void sub_00000001400657C0(TableArray_1400657C0* pArray, unsigned long long nCount)
{
    if (nCount < pArray->nCount)
    {
        Table_140066050* pFirst = pArray->pData + nCount;
        Table_140066050* pLast = pArray->pData + pArray->nCount;
        if (pFirst != pLast)
        {
            Destroy_1400657C0(pFirst, pLast);
            pArray->nCount = pFirst - pArray->pData;
        }
    }
    else if (nCount > pArray->nCount)
    {
        Reserve_1400657C0(pArray, nCount);
        Construct_1400657C0(pArray->pData + pArray->nCount, pArray->pData + nCount);
        pArray->nCount = nCount;
    }
}
