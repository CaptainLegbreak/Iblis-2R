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

struct Unknown_140C57B80
{
    void* pFields;                          // 0x00

    Unknown_140C57B80() : pFields(nullptr) {}
};

extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// A generated protobuf (2.x) message.
struct Entry_140C57B80
{
    const void* pVtbl;                      // 0x00
    Unknown_140C57B80 tUnknown;                     // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    unsigned int n20;                       // 0x20

    Entry_140C57B80(const Entry_140C57B80& tFrom) : pVtbl(g_00000001417CBF80)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    ~Entry_140C57B80() { (*(void (***)(Entry_140C57B80*, unsigned int))this)[0](this, 0); }
    void SharedCtor()
    {
        _cached_size_ = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Entry_140C57B80& tFrom);   // 0x00000001411765B0
};

struct Vector_140C57B80
{
    Entry_140C57B80* pData;                         // 0x00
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
            Entry_140C57B80* pNew = (Entry_140C57B80*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140C57B80), 8);
            Entry_140C57B80* pOut = pNew;
            Entry_140C57B80* pEnd = pData + nSize;
            for (Entry_140C57B80* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140C57B80(static_cast<Entry_140C57B80&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140C57B80* p = pData; p != pEnd; ++p)
                p->~Entry_140C57B80();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_140C57B80& EmplaceBack(const Entry_140C57B80& tValue);
};

// Appends an element and returns it.
// 0x0000000140C57B80
Entry_140C57B80& Vector_140C57B80::EmplaceBack(const Entry_140C57B80& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140C57B80* pTo = pData + nSize;
    new (pTo) Entry_140C57B80(tValue);
    ++nSize;
    return *pTo;
}
