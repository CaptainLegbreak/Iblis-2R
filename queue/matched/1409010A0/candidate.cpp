// iblis: std:c++17
// adds a pointer to the list under the lock
#include <new>
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void* pLock);
struct IMemory_1409010A0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1409010A0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

typedef void* Entry_1409010A0;

struct Vector_1409010A0
{
    Entry_1409010A0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Entry_1409010A0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Entry_1409010A0* p, Entry_1409010A0* pEnd, Entry_1409010A0* pTo)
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
            Entry_1409010A0* const pNew = static_cast<Entry_1409010A0*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1409010A0), 16));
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
    __forceinline void PushBack(const Entry_1409010A0& tValue);
};

__forceinline void Vector_1409010A0::PushBack(const Entry_1409010A0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1409010A0* const pTo = pData + nSize;
    if (nIndex < nSize)
        *(pTo) = pData[nIndex];
    else
        *(pTo) = tValue;
    ++nSize;
}
struct Owner_1409010A0
{
    char a00[0x820];
    Vector_1409010A0 tItems;           // 0x820

    void Add(void* pItem);
};

// 0x00000001409010A0
void Owner_1409010A0::Add(void* pItem)
{
    AcquireSRWLockExclusive(this);
    tItems.PushBack(pItem);
    ReleaseSRWLockExclusive(this);
}
