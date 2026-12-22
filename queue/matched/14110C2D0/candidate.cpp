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

extern const char g_00000001417CECD0[];   // 0x00000001417CECD0

// A generated protobuf (2.x) message.
struct Message_00000001411AACC0
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18
    unsigned long long f_20;                // 0x20
    unsigned long long f_28;                // 0x28
    unsigned long long f_30;                // 0x30
    unsigned long long f_38;                // 0x38
    unsigned long long f_40;                // 0x40
    unsigned long long f_48;                // 0x48

    Message_00000001411AACC0() : pVtbl(g_00000001417CECD0)
    {
        SharedCtor();
    }
    Message_00000001411AACC0(const Message_00000001411AACC0& tFrom) : pVtbl(g_00000001417CECD0)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        f_18 = 0;
        f_20 = 0;
        f_28 = 0;
        f_30 = 0;
        f_38 = 0;
        f_40 = 0;
        f_48 = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_00000001411AACC0& from);   // 0x00000001411AACC0
    void Destroy() { (*(void (***)(Message_00000001411AACC0*, unsigned int))this)[0](this, 0); }
};

struct Vector_000000014110C2D0
{
    Message_00000001411AACC0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired messages: copies them into a new block, then destroys the old ones.
// 0x000000014110C2D0
void Vector_000000014110C2D0::Reserve(unsigned long long nRequired)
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
        Message_00000001411AACC0* pNew = (Message_00000001411AACC0*)pfnAllocate(pAllocator, nNew * sizeof(Message_00000001411AACC0), 16);
        Message_00000001411AACC0* pOut = pNew;
        Message_00000001411AACC0* pEnd = pData + nSize;
        for (Message_00000001411AACC0* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Message_00000001411AACC0(*p);
        pEnd = pData + nSize;
        for (Message_00000001411AACC0* p = pData; p != pEnd; ++p)
            p->Destroy();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
