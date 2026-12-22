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

struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

// protobuf's GetEmptyString: makes sure the shared empty string exists and returns it.
inline ProtoString_1413B9650* GetEmptyString()
{
    sub_0000000140713320();
    return g_0000000141DEAF58;
}

struct Unknown_141128310
{
    void* pFields;                          // 0x00

    Unknown_141128310() : pFields(nullptr) {}
};

extern void* g_00000001417E1380[];   // 0x00000001417E1380

// A generated protobuf (2.x) message.
struct Entry_141128310
{
    const void* pVtbl;                      // 0x00
    Unknown_141128310 tUnknown;                     // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    ProtoString_1413B9650* p20;             // 0x20
    ProtoString_1413B9650* p28;             // 0x28

    __forceinline Entry_141128310(const Entry_141128310& tFrom) : pVtbl(g_00000001417E1380)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    ~Entry_141128310() { (*(void (***)(Entry_141128310*, unsigned int))this)[0](this, 0); }
    void SharedCtor()
    {
        GetEmptyString();
        _cached_size_ = 0;
        memset(&n18, 0, 8);
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        p20 = pEmpty;
        p28 = pEmpty;
        memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Entry_141128310& tFrom);   // 0x0000000141227730
};

struct Vector_141128310
{
    Entry_141128310* pData;                         // 0x00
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
            Entry_141128310* pNew = (Entry_141128310*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_141128310), 0x10);
            Entry_141128310* pOut = pNew;
            Entry_141128310* pEnd = pData + nSize;
            for (Entry_141128310* p = pData; p != pEnd; ++p, ++pOut)
                new (pOut) Entry_141128310(static_cast<Entry_141128310&&>(*p));
            pEnd = pData + nSize;
            for (Entry_141128310* p = pData; p != pEnd; ++p)
                p->~Entry_141128310();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_141128310& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x0000000141128310
void Vector_141128310::PushBack(const Entry_141128310& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    if (nIndex < nSize)
        new (pData + nSize) Entry_141128310(static_cast<const Entry_141128310&>(pData[nIndex]));
    else
        new (pData + nSize) Entry_141128310(tValue);
    ++nSize;
}
