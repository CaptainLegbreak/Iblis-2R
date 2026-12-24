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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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

extern void* g_00000001416DF278[];   // 0x00000001416DF278

// A generated protobuf (2.x) message.
struct Message_000000014110FD20
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18
    unsigned long long f_20;                // 0x20

    Message_000000014110FD20() : pVtbl(g_00000001416DF278)
    {
        SharedCtor();
    }
    Message_000000014110FD20(const Message_000000014110FD20& tFrom) : pVtbl(g_00000001416DF278)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        f_18 = 0;
        f_20 = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_000000014110FD20& from);   // 0x000000014110FD20
    void Destroy() { (*(void (***)(Message_000000014110FD20*, unsigned int))this)[0](this, 0); }
};

struct Vector_0000000141069E20
{
    Message_000000014110FD20* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired messages: copies them into a new block, then destroys the old ones.
// 0x0000000141069E20
void Vector_0000000141069E20::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Message_000000014110FD20* pNew = (Message_000000014110FD20*)pfnAllocate(pAllocator, nNew * sizeof(Message_000000014110FD20), 16);
        Message_000000014110FD20* pOut = pNew;
        Message_000000014110FD20* pEnd = pData + nSize;
        for (Message_000000014110FD20* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Message_000000014110FD20(*p);
        pEnd = pData + nSize;
        for (Message_000000014110FD20* p = pData; p != pEnd; ++p)
            p->Destroy();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
