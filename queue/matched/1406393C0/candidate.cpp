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

struct Tag_1406393C0
{
    unsigned long long n00;                 // 0x00
    unsigned int n08;                       // 0x08
    unsigned short n0C;                     // 0x0C
    unsigned short nTag;                    // 0x0E

    Tag_1406393C0(const Tag_1406393C0&) = default;
    // Moves the tagged head and the pointer that belongs to it.
    Tag_1406393C0(Tag_1406393C0& o, void*& pFrom, void*& pTo) : Tag_1406393C0(static_cast<const Tag_1406393C0&>(o))
    {
        void* p = pFrom;
        o.nTag = 0;
        pTo = p;
    }
    Tag_1406393C0(Tag_1406393C0&& o) : Tag_1406393C0(static_cast<const Tag_1406393C0&>(o)) { o.nTag = 0; }
};

struct Time_1406393C0
{
    int n00;                                // 0x00
    unsigned long long n08;                 // 0x08

    Time_1406393C0() : n00(0), n08(0) {}
};

struct Blocks_1406393C0
{
    void* p00;                              // 0x00
    void* pHeap;                            // 0x08
    void* pPooled;                          // 0x10
    unsigned long long n18;                 // 0x18
    unsigned long long n20;                 // 0x20
    unsigned long long n28;                 // 0x28

    Blocks_1406393C0(Blocks_1406393C0&& o)
        : p00(o.p00), pHeap(o.pHeap), pPooled(o.pPooled), n18(o.n18), n20(o.n20), n28(o.n28)
    {
        o.p00 = nullptr;
        o.pHeap = nullptr;
        o.pPooled = nullptr;
        o.n18 = 0;
        o.n20 = 0;
        o.n28 = 0;
    }
};

struct Heap_1406393C0
{
    Blocks_1406393C0 t00;                           // 0x00
    Time_1406393C0 t30;                             // 0x30

    Heap_1406393C0(Heap_1406393C0&& o) : t00(static_cast<Blocks_1406393C0&&>(o.t00)), t30(o.t30) {}
    ~Heap_1406393C0();   // 0x0000000140064AF0
};

struct Entry_1406393C0
{
    Tag_1406393C0 tHead;                            // 0x00
    void* p10;                              // 0x10
    void* pList;                            // 0x18
    Heap_1406393C0 t20;                             // 0x20

    Entry_1406393C0(Entry_1406393C0&& o) : tHead(o.tHead, o.p10, p10), pList(o.pList), t20(static_cast<Heap_1406393C0&&>(o.t20))
    {
        o.p10 = nullptr;
        o.pList = nullptr;
        o.t20.t30 = Time_1406393C0();
    }
    void Clear();   // 0x0000000140064970
    ~Entry_1406393C0() { Clear(); }
};

struct Vector_1406393C0
{
    Entry_1406393C0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the array to hold at least nRequired elements.
// 0x00000001406393C0
void Vector_1406393C0::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        Entry_1406393C0* pNew = (Entry_1406393C0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1406393C0), 0x10);
        Entry_1406393C0* pOut = pNew;
        Entry_1406393C0* pEnd = pData + nSize;
        for (Entry_1406393C0* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_1406393C0(static_cast<Entry_1406393C0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1406393C0* p = pData; p != pEnd; ++p)
                p->~Entry_1406393C0();
            if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
