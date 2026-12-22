// iblis: std:c++17
#include <atomic>
#include <new>
#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Unknown_140C50F90
{
    void* pFields;                          // 0x00

    Unknown_140C50F90() : pFields(nullptr) {}
};
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// A generated protobuf (2.x) message.
struct Message_140C50F90
{
    const void* pVtbl;                      // 0x00
    Unknown_140C50F90 tUnknown;                     // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    unsigned int n20;                       // 0x20

    Message_140C50F90(const Message_140C50F90& tFrom) : pVtbl(g_00000001417CBF80)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    ~Message_140C50F90()
    {
        pVtbl = g_00000001417CBF80;
        sub_0000000140A7CCF0(&tUnknown);
        pVtbl = g_000000014176C5F0;
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_140C50F90& tFrom);   // 0x00000001411765B0
};

struct Entry_140C50F90
{
    Message_140C50F90 t00;                          // 0x00
    unsigned long long n28;                 // 0x28
    bool b30;                               // 0x30

    Entry_140C50F90(const Entry_140C50F90& o) : t00(o.t00), n28(o.n28), b30(o.b30) {}
};

struct Vector_140C50F90
{
    Entry_140C50F90* pData;                         // 0x00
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
            Entry_140C50F90* pNew = (Entry_140C50F90*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140C50F90), 8);
            Entry_140C50F90* pOut = pNew;
            Entry_140C50F90* pEnd = pData + nSize;
            for (Entry_140C50F90* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140C50F90(static_cast<Entry_140C50F90&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140C50F90* p = pData; p != pEnd; ++p)
                p->~Entry_140C50F90();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_140C50F90& EmplaceBack(const Entry_140C50F90& tValue);
};

// Appends an element and returns it.
// 0x0000000140C50F90
Entry_140C50F90& Vector_140C50F90::EmplaceBack(const Entry_140C50F90& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140C50F90* pTo = new (pData + nSize) Entry_140C50F90(tValue);
    ++nSize;
    return *pTo;
}
