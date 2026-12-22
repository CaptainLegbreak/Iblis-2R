// Growth of an array of 80-byte records that start with a string: the records are moved to the new block, the old ones
// destroyed and the old block freed.
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060

    ~String_000000014005D060()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Id_140D5EBD0
{
    unsigned int aData[4];
};

struct Record_140D5EBD0
{
    String_000000014005D060 sName;              // 0x00
    int n28;                                    // 0x28
    int n2C;                                    // 0x2C
    bool b30;                                   // 0x30
    Id_140D5EBD0 tId;                           // 0x34
    int n44;                                    // 0x44
    int n48;                                    // 0x48
    int n4C;                                    // 0x4C
};

struct Array_140D5EBD0
{
    Record_140D5EBD0* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

inline void DestroyRange(Record_140D5EBD0* pFirst, Record_140D5EBD0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Record_140D5EBD0();
}

// 0x0000000140D5EBD0
void Array_140D5EBD0::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + (nCapacity >> 1);
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        typedef void* (*AllocateFn)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
        AllocateFn pfnAllocate = (*reinterpret_cast<AllocateFn**>(pAllocator))[1];
        Record_140D5EBD0* pNew = static_cast<Record_140D5EBD0*>(pfnAllocate(pAllocator, nNew * sizeof(Record_140D5EBD0), 16));
        Record_140D5EBD0* pFirst = pData;
        Record_140D5EBD0* pLast = pFirst + nSize;
        Record_140D5EBD0* pOut = pNew;
        for (; pFirst != pLast; ++pOut, ++pFirst)
            new (pOut) Record_140D5EBD0(static_cast<Record_140D5EBD0&&>(*pFirst));
        DestroyRange(pData, pData + nSize);
        if (!bNotOwned)
        {
            Record_140D5EBD0* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
