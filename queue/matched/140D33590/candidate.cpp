// iblis: std:c++17
// makes room for at least this many elements, moving them into new storage
#include <new>
struct IMemory_140D33590
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140D33590
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140D33590* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140D33590* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Box_140D33590
{
    void* pMemory;                          // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char a18[0x10];                         // 0x18

    __forceinline ~Box_140D33590()
    {
        if (!bBorrowed)
        {
            void* const pOld = pMemory;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Entry_140C21060
{
    Box_140D33590 tName;                            // 0x00
    Box_140D33590 tText;                            // 0x28
    char a50[0x30];                         // 0x50
};
Entry_140C21060* sub_0000000140C21060(Entry_140C21060* pFirst, Entry_140C21060* pLast, Entry_140C21060* pTo);   // 0x0000000140C21060

struct Vector_140D33590
{
    Entry_140C21060* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140D33590* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140D33590*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140D33590**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Entry_140C21060* p, Entry_140C21060* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Entry_140C21060();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Entry_140C21060* const pNew = static_cast<Entry_140C21060*>(Allocate(nNew * sizeof(Entry_140C21060), 16));
            sub_0000000140C21060((Entry_140C21060*)pData, (Entry_140C21060*)(pData + nSize), pNew);
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void Room(unsigned long long nWanted);
};

// 0x0000000140D33590
void Vector_140D33590::Room(unsigned long long nWanted)
{
    Reserve(nWanted);
}
