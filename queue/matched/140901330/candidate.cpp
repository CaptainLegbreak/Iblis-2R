// iblis: std:c++17
// adds a pointer to the list under the lock
#include <new>
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void* pLock);
struct IMemory_140901330
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140901330* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

typedef void* Entry_140901330;

struct Vector_140901330
{
    Entry_140901330* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_140901330& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Entry_140901330* p, Entry_140901330* pEnd, Entry_140901330* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Entry_140901330* const pNew = static_cast<Entry_140901330*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140901330), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_140901330& tValue);
};

__forceinline void Vector_140901330::PushBack(const Entry_140901330& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140901330* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}
struct Owner_140901330
{
    char a00[0x8];
    Vector_140901330 tItems;           // 0x8

    void Add(void* pItem);
};

// 0x0000000140901330
void Owner_140901330::Add(void* pItem)
{
    AcquireSRWLockExclusive(this);
    tItems.PushBack(pItem);
    ReleaseSRWLockExclusive(this);
}
