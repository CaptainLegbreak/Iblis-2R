// iblis: std:c++17
#include <atomic>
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

struct Object_14132A370;
typedef Object_14132A370* Entry_14132A370;

struct Vector_14132A370
{
    Entry_14132A370* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_14132A370* pNew = (Entry_14132A370*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_14132A370), 0x10);
            Entry_14132A370* pOut = pNew;
            Entry_14132A370* pEnd = pData + nSize;
            for (Entry_14132A370* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14132A370(static_cast<Entry_14132A370&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_14132A370& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Entry_14132A370(nIndex < nSize ? pData[nIndex] : tValue);
        ++nSize;
    }
};

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
struct Lock_141329650;
Lock_141329650* sub_0000000141329650();   // 0x0000000141329650
Vector_14132A370* sub_00000001413296D0();   // 0x00000001413296D0
// iblis: differs the same object seen through this vector element

// Adds an object to the global list under its lock.
// 0x000000014132A370
void sub_000000014132A370(Object_14132A370* pObject)
{
    CRITICAL_SECTION* pLock = (CRITICAL_SECTION*)sub_0000000141329650();
    EnterCriticalSection(pLock);
    Vector_14132A370* pList = sub_00000001413296D0();
    Object_14132A370* pEntry = pObject;
    pList->PushBack(pEntry);
    LeaveCriticalSection(pLock);
}
