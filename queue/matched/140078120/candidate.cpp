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

struct RepeatedScalar_Message
{
    void* pElements;                        // 0x00
    int nCurrent;                           // 0x08
    int nTotal;                             // 0x0C
    RepeatedScalar_Message() : pElements(nullptr), nCurrent(0), nTotal(0) {}
};

extern const char g_000000014165ED20[];   // 0x000000014165ED20

// A generated protobuf (2.x) message.
struct Message_00000001406B9460
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18
    RepeatedField_Message f_20;             // 0x20
    unsigned long long f_38;                // 0x38
    unsigned long long f_40;                // 0x40
    unsigned long long f_48;                // 0x48
    unsigned long long f_50;                // 0x50

    Message_00000001406B9460() : pVtbl(g_000000014165ED20)
    {
        SharedCtor();
    }
    Message_00000001406B9460(const Message_00000001406B9460& tFrom) : pVtbl(g_000000014165ED20)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        f_18 = 0;
        f_38 = 0;
        f_40 = 0;
        f_48 = 0;
        f_50 = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_00000001406B9460& from);   // 0x00000001406B9460
    void Destroy() { (*(void (***)(Message_00000001406B9460*, unsigned int))this)[0](this, 0); }
};

struct Message_1406B87A0
{
    Message_00000001406B9460 tMessage;  // 0x00
    int nStatus;                            // 0x58

    Message_1406B87A0(const Message_1406B87A0& tOther) : tMessage(tOther.tMessage), nStatus(tOther.nStatus) {}
};
void sub_00000001406B87A0(Message_1406B87A0* pMessage);   // 0x00000001406B87A0

struct Vector_0000000140078120
{
    Message_1406B87A0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x0000000140078120
void Vector_0000000140078120::Reserve(unsigned long long nRequired)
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
        Message_1406B87A0* pNew = (Message_1406B87A0*)pfnAllocate(pAllocator, nNew * sizeof(Message_1406B87A0), 16);
        Message_1406B87A0* pOut = pNew;
        Message_1406B87A0* pEnd = pData + nSize;
        for (Message_1406B87A0* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Message_1406B87A0(*p);
        pEnd = pData + nSize;
        for (Message_1406B87A0* p = pData; p != pEnd; ++p)
            sub_00000001406B87A0(p);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
