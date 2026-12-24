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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_1412A3DC0;
typedef Object_1412A3DC0* Entry_1412A3DC0;

struct Vector_1412A3DC0
{
    Entry_1412A3DC0* pData;                         // 0x00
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
            Entry_1412A3DC0* pNew = (Entry_1412A3DC0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1412A3DC0), 0x10);
            Entry_1412A3DC0* pOut = pNew;
            Entry_1412A3DC0* pEnd = pData + nSize;
            for (Entry_1412A3DC0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1412A3DC0(static_cast<Entry_1412A3DC0&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_1412A3DC0& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Entry_1412A3DC0(nIndex < nSize ? pData[nIndex] : tValue);
        ++nSize;
    }
};

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
struct Lock_1412A3080;
Lock_1412A3080* sub_00000001412A3080();   // 0x00000001412A3080
Vector_1412A3DC0* sub_00000001412A3100();   // 0x00000001412A3100
// iblis: differs the same object seen through this vector element

// Adds an object to the global list under its lock.
// 0x00000001412A3DC0
void sub_00000001412A3DC0(Object_1412A3DC0* pObject)
{
    CRITICAL_SECTION* pLock = (CRITICAL_SECTION*)sub_00000001412A3080();
    EnterCriticalSection(pLock);
    Vector_1412A3DC0* pList = sub_00000001412A3100();
    Object_1412A3DC0* pEntry = pObject;
    pList->PushBack(pEntry);
    LeaveCriticalSection(pLock);
}
