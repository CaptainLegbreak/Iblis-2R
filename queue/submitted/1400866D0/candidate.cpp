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

extern const char g_000000014174B8E8[];   // 0x000000014174B8E8

// A generated protobuf (2.x) message.
struct Message_0000000140729160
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

    Message_0000000140729160() : pVtbl(g_000000014174B8E8)
    {
        SharedCtor();
    }
    Message_0000000140729160(const Message_0000000140729160& tFrom) : pVtbl(g_000000014174B8E8)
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
    void MergeFrom(const Message_0000000140729160& from);   // 0x0000000140729160
    void Destroy() { (*(void (***)(Message_0000000140729160*, unsigned int))this)[0](this, 0); }
};

struct Message_1407284A0
{
    Message_0000000140729160 tMessage;  // 0x00
    int nStatus = 0;                        // 0x58
};
void sub_00000001407284A0(Message_1407284A0* pMessage);   // 0x00000001407284A0
struct Vector_0000000140086EE0
{
    Message_1407284A0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    static void Destroy(Message_1407284A0* pFirst, Message_1407284A0* pLast)
    {
        for (; pFirst != pLast; ++pFirst)
            sub_00000001407284A0(pFirst);
    }
    void EraseTail(Message_1407284A0* pFirst, Message_1407284A0* pLast)
    {
        if (pFirst != pLast)
        {
            Message_1407284A0* pEnd = pData + nSize;
            for (; pLast != pEnd; ++pFirst, ++pLast)
                *pFirst = *pLast;
            Destroy(pFirst, pEnd);
            nSize = pFirst - pData;
        }
    }
    void Reserve(unsigned long long nRequired);   // 0x0000000140086EE0
    void sub_00000001400866D0(unsigned long long nNewSize);
};
// Resizes the vector: destroys the tail, or grows it and value-initialises the new messages.
// 0x00000001400866D0
void Vector_0000000140086EE0::sub_00000001400866D0(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        EraseTail(pData + nNewSize, pData + nSize);
    }
    else if (nNewSize > nSize)
    {
        Reserve(nNewSize);
        for (Message_1407284A0 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
            new (p) Message_1407284A0();
        nSize = nNewSize;
    }
}
