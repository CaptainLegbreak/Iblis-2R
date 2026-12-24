// iblis: std:c++17
// adds an empty element at the end
#include <new>
#include <string.h>
struct IMemory_141070380
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_141070380
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_141070380* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_141070380* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

extern void* g_00000001416E5810[];   // 0x00000001416E5810
struct Message_0000000141141380
{
    const void* const* pVtbl;               // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24

    __forceinline Message_0000000141141380() : pVtbl((const void* const*)g_00000001416E5810), p08(nullptr) { n14 = 0; memset(&n10, 0, 4); n18 = 0; n1C = 0; n20 = 0; n24 = 0; }
    void MergeFrom(const Message_0000000141141380& tOther);   // 0x0000000141141380
    __forceinline Message_0000000141141380(Message_0000000141141380&& t) : Message_0000000141141380() { MergeFrom(t); }
    __forceinline ~Message_0000000141141380() { reinterpret_cast<void (*)(Message_0000000141141380*, unsigned int)>(const_cast<void*>(pVtbl[0]))(this, 0); }
};

struct Vector_141070380
{
    Message_0000000141141380* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_141070380* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_141070380*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_141070380**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Message_0000000141141380* p, Message_0000000141141380* pEnd, Message_0000000141141380* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Message_0000000141141380(static_cast<Message_0000000141141380&&>(*p));
    }
    static __forceinline void DestroyRange(Message_0000000141141380* p, Message_0000000141141380* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Message_0000000141141380();
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Message_0000000141141380* const pNew = static_cast<Message_0000000141141380*>(Allocate(nNew * sizeof(Message_0000000141141380), 16));
            MoveRange(pData, pData + nSize, pNew);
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
    Message_0000000141141380* Add();
};

// 0x0000000141070380
Message_0000000141141380* Vector_141070380::Add()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Message_0000000141141380* const pTo = pData + nSize;
    new (pTo) Message_0000000141141380();
    ++nSize;
    return pTo;
}
