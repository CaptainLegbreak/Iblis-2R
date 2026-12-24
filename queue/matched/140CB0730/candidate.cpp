// iblis: std:c++17
// makes room for at least this many elements, moving them into new storage
#include <new>
struct IMemory_140CB0730
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140CB0730
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140CB0730* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140CB0730* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Box_140CB0730
{
    void* pMemory;                          // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char a18[0x10];                         // 0x18

    __forceinline ~Box_140CB0730()
    {
        if (!bBorrowed)
        {
            void* const pOld = pMemory;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Entry_140BA6390
{
    Box_140CB0730 tName;                            // 0x00
    Box_140CB0730 tText;                            // 0x28
    char a50[0x30];                         // 0x50
};
Entry_140BA6390* sub_0000000140BA6390(Entry_140BA6390* pFirst, Entry_140BA6390* pLast, Entry_140BA6390* pTo);   // 0x0000000140BA6390

struct Vector_140CB0730
{
    Entry_140BA6390* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140CB0730* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140CB0730*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140CB0730**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Entry_140BA6390* p, Entry_140BA6390* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Entry_140BA6390();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Entry_140BA6390* const pNew = static_cast<Entry_140BA6390*>(Allocate(nNew * sizeof(Entry_140BA6390), 16));
            sub_0000000140BA6390((Entry_140BA6390*)pData, (Entry_140BA6390*)(pData + nSize), pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void Room(unsigned long long nWanted);
};

// 0x0000000140CB0730
void Vector_140CB0730::Room(unsigned long long nWanted)
{
    Reserve(nWanted);
}
