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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_140A2C8D0;
void sub_0000000140A2C8D0(Array_140A2C8D0* pArray, void* const* pValue);   // 0x0000000140A2C8D0

struct Item_140A35F40
{
    char unk0x00[0x30];
    void* pOwner;                           // 0x30
    char unk0x38[0x20];
    void* pKey;                             // 0x58
};
struct Vector_140A35F40
{
    Item_140A35F40** pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_140A35F40*& operator[](unsigned long long n) { return pData[n]; }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Item_140A35F40** pNew = (Item_140A35F40**)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_140A35F40*), 0x10);
            Item_140A35F40** pOut = pNew;
            Item_140A35F40** pEnd = pData + nSize;
            for (Item_140A35F40** p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Item_140A35F40*(*p);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(Item_140A35F40* const& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_140A35F40** pTo = &pData[nSize];
        *pTo = nIndex < nSize ? pData[nIndex] : tValue;
        ++nSize;
    }
};

struct Guard_140A35F40
{
    _RTL_SRWLOCK& tLock;

    __forceinline Guard_140A35F40(_RTL_SRWLOCK& t) : tLock(t) { AcquireSRWLockExclusive(&tLock); }
    __forceinline ~Guard_140A35F40() { ReleaseSRWLockExclusive(&tLock); }
};
struct Registry_140A35F40
{
    char unk0x00[0x28];
    _RTL_SRWLOCK tLock;                     // 0x28
    char unk0x30[0x28];
    char tOwners[0x18];                     // 0x58
    char tKeys[0x18];                       // 0x70
    Vector_140A35F40 tItems;                        // 0x88
};

// Registers an item under the lock: its owner, the item itself and its key.
// 0x0000000140A35F40
void sub_0000000140A35F40(Registry_140A35F40* pRegistry, Item_140A35F40* pItem)
{
    Item_140A35F40* pEntry = pItem;
    Guard_140A35F40 tGuard(pRegistry->tLock);
    {
        void* pOwner = pItem->pOwner;
        sub_0000000140A2C8D0((Array_140A2C8D0*)pRegistry->tOwners, &pOwner);
    }
    pRegistry->tItems.PushBack(pEntry);
    sub_0000000140A2C8D0((Array_140A2C8D0*)pRegistry->tKeys, &pItem->pKey);
}
