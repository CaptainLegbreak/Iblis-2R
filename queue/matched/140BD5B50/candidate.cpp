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

struct Unknown_140BD5B50
{
    void* pFields;                          // 0x00

    Unknown_140BD5B50() : pFields(nullptr) {}
};
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* g_00000001416DE220[];   // 0x00000001416DE220

// A generated protobuf (2.x) message.
struct Message_140BD5B50
{
    const void* pVtbl;                      // 0x00
    Unknown_140BD5B50 tUnknown;                     // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    unsigned int n20;                       // 0x20

    Message_140BD5B50(const Message_140BD5B50& tFrom) : pVtbl(g_00000001416DE220)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    ~Message_140BD5B50()
    {
        pVtbl = g_00000001416DE220;
        sub_0000000140A02FE0(&tUnknown);
        pVtbl = g_000000014167F0C8;
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_140BD5B50& tFrom);   // 0x00000001410F2100
};

struct Entry_140BD5B50
{
    Message_140BD5B50 t00;                          // 0x00
    unsigned long long n28;                 // 0x28
    bool b30;                               // 0x30

    Entry_140BD5B50(const Entry_140BD5B50& o) : t00(o.t00), n28(o.n28), b30(o.b30) {}
};

struct Vector_140BD5B50
{
    Entry_140BD5B50* pData;                         // 0x00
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
            Entry_140BD5B50* pNew = (Entry_140BD5B50*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140BD5B50), 8);
            Entry_140BD5B50* pOut = pNew;
            Entry_140BD5B50* pEnd = pData + nSize;
            for (Entry_140BD5B50* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140BD5B50(static_cast<Entry_140BD5B50&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140BD5B50* p = pData; p != pEnd; ++p)
                p->~Entry_140BD5B50();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_140BD5B50& EmplaceBack(const Entry_140BD5B50& tValue);
};

// Appends an element and returns it.
// 0x0000000140BD5B50
Entry_140BD5B50& Vector_140BD5B50::EmplaceBack(const Entry_140BD5B50& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140BD5B50* pTo = new (pData + nSize) Entry_140BD5B50(tValue);
    ++nSize;
    return *pTo;
}
