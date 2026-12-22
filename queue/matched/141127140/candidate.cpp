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

struct Unknown_141127140
{
    void* pFields;                          // 0x00

    Unknown_141127140() : pFields(nullptr) {}
};

extern char g_00000001417CE4C0[];   // 0x00000001417CE4C0

// A generated protobuf (2.x) message.
struct Entry_141127140
{
    const void* pVtbl;                      // 0x00
    Unknown_141127140 tUnknown;                     // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    void* p18;                              // 0x18
    unsigned long long n20;                 // 0x20
    unsigned long long n28;                 // 0x28
    unsigned long long n30;                 // 0x30

    Entry_141127140(const Entry_141127140& tFrom) : pVtbl((void**)g_00000001417CE4C0)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    ~Entry_141127140() { (*(void (***)(Entry_141127140*, unsigned int))this)[0](this, 0); }
    void SharedCtor()
    {
        _cached_size_ = 0;
        p18 = nullptr;
        n20 = 0;
        n28 = 0;
        n30 = 0;
        memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Entry_141127140& tFrom);   // 0x00000001411AC190
};

struct Vector_141127140
{
    Entry_141127140* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Grow() { Reserve(nCapacity + 1); }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + (nCapacity + nCapacity / 2 >= nRequired ? nCapacity / 2 : nRequired - nCapacity);
            nCapacity = nNew;
            Entry_141127140* pNew = (Entry_141127140*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_141127140), 0x10);
            Entry_141127140* pOut = pNew;
            Entry_141127140* pEnd = pData + nSize;
            for (Entry_141127140* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_141127140(static_cast<Entry_141127140&&>(*p));
            pEnd = pData + nSize;
            for (Entry_141127140* p = pData; p != pEnd; ++p)
                p->~Entry_141127140();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_141127140& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x0000000141127140
void Vector_141127140::PushBack(const Entry_141127140& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Grow();
    Entry_141127140* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_141127140(static_cast<const Entry_141127140&>(pData[nIndex]));
    else
        new (pTo) Entry_141127140(tValue);
    ++nSize;
}
