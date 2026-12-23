// iblis: std:c++17
// adds an empty element at the end
#include <new>
#include <string.h>
struct IMemory_1410F4660
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1410F4660
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1410F4660* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1410F4660* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

extern void* g_00000001417D2E00[];   // 0x00000001417D2E00
// iblis: differs the same global, seen through the types this unit names
struct Message_00000001411C5AE0
{
    const void* const* pVtbl;               // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24

    __forceinline Message_00000001411C5AE0() : pVtbl((const void* const*)g_00000001417D2E00), p08(nullptr) { n14 = 0; memset(&n10, 0, 4); n18 = 0; n1C = 0; n20 = 0; n24 = 0; }
    void MergeFrom(const Message_00000001411C5AE0& tOther);   // 0x00000001411C5AE0
    __forceinline Message_00000001411C5AE0(Message_00000001411C5AE0&& t) : Message_00000001411C5AE0() { MergeFrom(t); }
    __forceinline ~Message_00000001411C5AE0() { reinterpret_cast<void (*)(Message_00000001411C5AE0*, unsigned int)>(const_cast<void*>(pVtbl[0]))(this, 0); }
};

struct Vector_1410F4660
{
    Message_00000001411C5AE0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1410F4660* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1410F4660*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1410F4660**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Message_00000001411C5AE0* p, Message_00000001411C5AE0* pEnd, Message_00000001411C5AE0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Message_00000001411C5AE0(static_cast<Message_00000001411C5AE0&&>(*p));
    }
    static __forceinline void DestroyRange(Message_00000001411C5AE0* p, Message_00000001411C5AE0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Message_00000001411C5AE0();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Message_00000001411C5AE0* const pNew = static_cast<Message_00000001411C5AE0*>(Allocate(nNew * sizeof(Message_00000001411C5AE0), 16));
            MoveRange(pData, pData + nSize, pNew);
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
    Message_00000001411C5AE0* Add();
};

// 0x00000001410F4660
Message_00000001411C5AE0* Vector_1410F4660::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Message_00000001411C5AE0* const pTo = pData + nSize;
    new (pTo) Message_00000001411C5AE0();
    ++nSize;
    return pTo;
}
