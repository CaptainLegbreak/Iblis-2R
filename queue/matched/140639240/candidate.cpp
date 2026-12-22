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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Shared_000000014063F490
{
    char ab00[0xC4];                        // 0x00
    std::atomic<long> nRefs;                // 0xC4
};
void sub_0000000140642DF0(Shared_000000014063F490* pShared);   // 0x0000000140642DF0
// iblis: differs it takes the object to release (rcx is set for the call here)
extern const void* const g_0000000141658B80;   // 0x0000000141658B80

struct Handle
{
    const void* p;                          // 0x00
    Handle(const Handle& o) : p(o.p) {}
    void Clear() { p = g_0000000141658B80; }
};
struct Owner
{
    Shared_000000014063F490* pOwner;        // 0x00
    Owner(const Owner& o) : pOwner(o.pOwner) { if (pOwner) pOwner->nRefs.fetch_add(1); }
    void Clear()
    {
        if (pOwner)
            sub_0000000140642DF0(pOwner);
        pOwner = nullptr;
    }
    ~Owner() { Clear(); }
};
struct Entry_140639240
{
    Handle tHandle;                        // 0x00
    Owner tOwner;                           // 0x08

    Entry_140639240(const Entry_140639240&) = default;
    ~Entry_140639240() { tHandle.Clear(); }
};

struct Vector_0000000140639240
{
    Entry_140639240* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x0000000140639240
void Vector_0000000140639240::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_140639240* pNew = (Entry_140639240*)pfnAllocate(pAllocator, nNew * sizeof(Entry_140639240), 16);
        Entry_140639240* pOut = pNew;
        Entry_140639240* pEnd = pData + nSize;
        for (Entry_140639240* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_140639240(*p);
        pEnd = pData + nSize;
        for (Entry_140639240* p = pData; p != pEnd; ++p)
            p->~Entry_140639240();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
