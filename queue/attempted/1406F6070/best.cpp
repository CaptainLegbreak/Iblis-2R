// Moves a vector of 0xD0-byte records (a string with its own buffer, then plain fields). The
// capacity's top bit marks storage the vector does not own: owned storage is taken over; otherwise the records are
// moved one by one into storage of its own.
#include <new>
#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18
    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

struct Record_1406F6070
{
    String_1402A5050 tName;                     // 0x00
    struct Tail { int nValue; float aValues[4]; int nLast; } tTail;   // 0xB8
};

struct Vector_1406F6070
{
    Record_1406F6070* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

inline Record_1406F6070* Move(Record_1406F6070* pFirst, Record_1406F6070* pLast, Record_1406F6070* pOut)
{
    for (; pFirst != pLast; ++pFirst, ++pOut)
        new (pOut) Record_1406F6070(std::move(*pFirst));
    return pOut;
}

// 0x00000001406F6070
void sub_00000001406F6070(Vector_1406F6070* pDest, Vector_1406F6070* pSource)
{
    if (!pSource->bNotOwned)
    {
        Record_1406F6070* pData = pSource->pData;
        pDest->bNotOwned = 0;
        pDest->pData = pData;
        pDest->nSize = pSource->nSize;
        pDest->nCapacity = pSource->nCapacity;
        pSource->pData = nullptr;
        pSource->nSize = 0;
        pSource->nCapacity = 0;
        return;
    }

    pDest->nSize = 0;
    Record_1406F6070* pFirst = pSource->pData;
    Record_1406F6070* pLast = pFirst + pSource->nSize;
    long long nCount = pLast - pFirst;
    if ((unsigned long long)nCount > pDest->nCapacity || !pDest->bNotOwned)
    {
        pDest->pData = (Record_1406F6070*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Record_1406F6070), 16);
        pDest->bNotOwned = 0;
        pDest->nCapacity = nCount;
    }
    Move(pFirst, pLast, pDest->pData);
    pDest->nSize = nCount;
}
