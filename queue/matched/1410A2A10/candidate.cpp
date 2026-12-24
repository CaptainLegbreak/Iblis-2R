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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Unknown_1410A2A10
{
    void* pFields;                          // 0x00

    Unknown_1410A2A10() : pFields(nullptr) {}
};

extern char g_00000001416E10B8[];   // 0x00000001416E10B8

// A generated protobuf (2.x) message.
struct Entry_1410A2A10
{
    const void* pVtbl;                      // 0x00
    Unknown_1410A2A10 tUnknown;                     // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    void* p18;                              // 0x18
    unsigned long long n20;                 // 0x20
    unsigned long long n28;                 // 0x28
    unsigned long long n30;                 // 0x30

    Entry_1410A2A10(const Entry_1410A2A10& tFrom) : pVtbl((void**)g_00000001416E10B8)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    ~Entry_1410A2A10() { (*(void (***)(Entry_1410A2A10*, unsigned int))this)[0](this, 0); }
    void SharedCtor()
    {
        _cached_size_ = 0;
        p18 = nullptr;
        n20 = 0;
        n28 = 0;
        n30 = 0;
        memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Entry_1410A2A10& tFrom);   // 0x0000000141127AD0
};

struct Vector_1410A2A10
{
    Entry_1410A2A10* pData;                         // 0x00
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
            Entry_1410A2A10* pNew = (Entry_1410A2A10*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1410A2A10), 0x10);
            Entry_1410A2A10* pOut = pNew;
            Entry_1410A2A10* pEnd = pData + nSize;
            for (Entry_1410A2A10* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1410A2A10(static_cast<Entry_1410A2A10&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1410A2A10* p = pData; p != pEnd; ++p)
                p->~Entry_1410A2A10();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_1410A2A10& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001410A2A10
void Vector_1410A2A10::PushBack(const Entry_1410A2A10& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Grow();
    Entry_1410A2A10* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_1410A2A10(static_cast<const Entry_1410A2A10&>(pData[nIndex]));
    else
        new (pTo) Entry_1410A2A10(tValue);
    ++nSize;
}
