#include <new>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1409B9CC0;
void sub_00000001409B9CC0(Array_1409B9CC0* pArray, void* const* pValue);   // 0x00000001409B9CC0

struct Item_1409C3250
{
    char unk0x00[0x30];
    void* pOwner;                           // 0x30
    char unk0x38[0x20];
    void* pKey;                             // 0x58
};
struct Vector_1409C3250
{
    Item_1409C3250** pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1409C3250*& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Item_1409C3250** pNew = (Item_1409C3250**)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_1409C3250*), 0x10);
            Item_1409C3250** pOut = pNew;
            Item_1409C3250** pEnd = pData + nSize;
            for (Item_1409C3250** p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Item_1409C3250*(*p);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(Item_1409C3250* const& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_1409C3250** pTo = &pData[nSize];
        *pTo = nIndex < nSize ? pData[nIndex] : tValue;
        ++nSize;
    }
};

struct Guard_1409C3250
{
    _RTL_SRWLOCK& tLock;

    __forceinline Guard_1409C3250(_RTL_SRWLOCK& t) : tLock(t) { AcquireSRWLockExclusive(&tLock); }
    __forceinline ~Guard_1409C3250() { ReleaseSRWLockExclusive(&tLock); }
};
struct Registry_1409C3250
{
    char unk0x00[0x28];
    _RTL_SRWLOCK tLock;                     // 0x28
    char unk0x30[0x28];
    char tOwners[0x18];                     // 0x58
    char tKeys[0x18];                       // 0x70
    Vector_1409C3250 tItems;                        // 0x88
};

// Registers an item under the lock: its owner, the item itself and its key.
// 0x00000001409C3250
void sub_00000001409C3250(Registry_1409C3250* pRegistry, Item_1409C3250* pItem)
{
    Item_1409C3250* pEntry = pItem;
    Guard_1409C3250 tGuard(pRegistry->tLock);
    {
        void* pOwner = pItem->pOwner;
        sub_00000001409B9CC0((Array_1409B9CC0*)pRegistry->tOwners, &pOwner);
    }
    pRegistry->tItems.PushBack(pEntry);
    sub_00000001409B9CC0((Array_1409B9CC0*)pRegistry->tKeys, &pItem->pKey);
}
