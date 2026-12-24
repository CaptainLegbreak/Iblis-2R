#include <atomic>
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Shared_00000001405CFB20
{
    char ab00[0xC4];                        // 0x00
    std::atomic<long> nRefs;                // 0xC4
};
void Release(Shared_00000001405CFB20* pShared);   // 0x00000001405D3480
// iblis: differs it takes the object to release (rcx is set for the call here)
extern const void* const g_0000000141576DD0;   // 0x0000000141576DD0

struct Handle
{
    const void* p;                          // 0x00
    Handle(const Handle& o) : p(o.p) {}
    void Clear() { p = g_0000000141576DD0; }
};
struct Owner
{
    Shared_00000001405CFB20* pOwner;        // 0x00
    Owner(const Owner& o) : pOwner(o.pOwner) { if (pOwner) pOwner->nRefs.fetch_add(1); }
    void Clear()
    {
        if (pOwner)
            Release(pOwner);
        pOwner = nullptr;
    }
    ~Owner() { Clear(); }
};
struct Entry_1405C98D0
{
    Handle tHandle;                        // 0x00
    Owner tOwner;                           // 0x08

    Entry_1405C98D0(const Entry_1405C98D0&) = default;
    ~Entry_1405C98D0() { tHandle.Clear(); }
};

struct Vector_00000001405C98D0
{
    Entry_1405C98D0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x00000001405C98D0
void Vector_00000001405C98D0::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_1405C98D0* pNew = (Entry_1405C98D0*)pfnAllocate(pAllocator, nNew * sizeof(Entry_1405C98D0), 16);
        Entry_1405C98D0* pOut = pNew;
        Entry_1405C98D0* pEnd = pData + nSize;
        for (Entry_1405C98D0* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_1405C98D0(*p);
        pEnd = pData + nSize;
        for (Entry_1405C98D0* p = pData; p != pEnd; ++p)
            p->~Entry_1405C98D0();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
