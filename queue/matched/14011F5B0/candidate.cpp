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

extern void* g_0000000141660C08[];   // 0x0000000141660C08

// A generated protobuf (2.x) message.
struct Message_00000001406C7910
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18
    unsigned long long f_20;                // 0x20
    RepeatedField_Message f_28;             // 0x28
    unsigned long long f_40;                // 0x40

    Message_00000001406C7910() : pVtbl(g_0000000141660C08)
    {
        SharedCtor();
    }
    Message_00000001406C7910(const Message_00000001406C7910& tFrom) : pVtbl(g_0000000141660C08)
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
    void MergeFrom(const Message_00000001406C7910& from);   // 0x00000001406C7910
    void Destroy() { (*(void (***)(Message_00000001406C7910*, unsigned int))this)[0](this, 0); }
};

struct Message_1406C6E70
{
    Message_00000001406C7910 tMessage;  // 0x00
    int nStatus = 0;                        // 0x48
};
void sub_00000001406C6E70(Message_1406C6E70* pMessage);   // 0x00000001406C6E70
struct Vector_000000014011F6E0
{
    Message_1406C6E70* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    static void Destroy(Message_1406C6E70* pFirst, Message_1406C6E70* pLast)
    {
        for (; pFirst != pLast; ++pFirst)
            sub_00000001406C6E70(pFirst);
    }
    void EraseTail(Message_1406C6E70* pFirst, Message_1406C6E70* pLast)
    {
        if (pFirst != pLast)
        {
            Message_1406C6E70* pEnd = pData + nSize;
            for (; pLast != pEnd; ++pFirst, ++pLast)
                *pFirst = *pLast;
            Destroy(pFirst, pEnd);
            nSize = pFirst - pData;
        }
    }
    void Reserve(unsigned long long nRequired);   // 0x000000014011F6E0
    void sub_000000014011F5B0(unsigned long long nNewSize);
};
// Resizes the vector: destroys the tail, or grows it and value-initialises the new messages.
// 0x000000014011F5B0
void Vector_000000014011F6E0::sub_000000014011F5B0(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        EraseTail(pData + nNewSize, pData + nSize);
    }
    else if (nNewSize > nSize)
    {
        Reserve(nNewSize);
        for (Message_1406C6E70 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
            new (p) Message_1406C6E70();
        nSize = nNewSize;
    }
}
