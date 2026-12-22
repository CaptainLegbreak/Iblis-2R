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

struct UnknownFieldSet_Message
{
    void* pFields;                          // 0x00
    UnknownFieldSet_Message() : pFields(nullptr) {}
};

struct RepeatedField_Message
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10
    RepeatedField_Message() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
};

struct RepeatedScalar_Message
{
    void* pElements;                        // 0x00
    int nCurrent;                           // 0x08
    int nTotal;                             // 0x0C
    RepeatedScalar_Message() : pElements(nullptr), nCurrent(0), nTotal(0) {}
};

extern void* g_000000014174D7C8[];   // 0x000000014174D7C8

// A generated protobuf (2.x) message.
struct Message_0000000140737610
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18
    unsigned long long f_20;                // 0x20
    RepeatedField_Message f_28;             // 0x28
    unsigned long long f_40;                // 0x40

    Message_0000000140737610() : pVtbl(g_000000014174D7C8)
    {
        SharedCtor();
    }
    Message_0000000140737610(const Message_0000000140737610& tFrom) : pVtbl(g_000000014174D7C8)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        f_18 = 0;
        f_20 = 0;
        f_40 = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_0000000140737610& from);   // 0x0000000140737610
    void Destroy() { (*(void (***)(Message_0000000140737610*, unsigned int))this)[0](this, 0); }
};

struct Message_140736B70
{
    Message_0000000140737610 tMessage;  // 0x00
    int nStatus;                            // 0x48

    Message_140736B70(const Message_140736B70& tOther) : tMessage(tOther.tMessage), nStatus(tOther.nStatus) {}
};
void sub_0000000140736B70(Message_140736B70* pMessage);   // 0x0000000140736B70

struct Vector_0000000140144AE0
{
    Message_140736B70* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x0000000140144AE0
void Vector_0000000140144AE0::Reserve(unsigned long long nRequired)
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
        Message_140736B70* pNew = (Message_140736B70*)pfnAllocate(pAllocator, nNew * sizeof(Message_140736B70), 16);
        Message_140736B70* pOut = pNew;
        Message_140736B70* pEnd = pData + nSize;
        for (Message_140736B70* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Message_140736B70(*p);
        pEnd = pData + nSize;
        for (Message_140736B70* p = pData; p != pEnd; ++p)
            sub_0000000140736B70(p);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
