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

extern const char g_00000001417A5C38[];   // 0x00000001417A5C38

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

    Message_0000000140729160() : pVtbl(g_00000001417A5C38)
    {
        SharedCtor();
    }
    Message_0000000140729160(const Message_0000000140729160& tFrom) : pVtbl(g_00000001417A5C38)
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

struct Entry_140C94550
{
    Message_0000000140729160 tMessage;  // 0x00
    int nStatus = 0;                        // 0x58
};
struct Message_140D74B80;
void sub_0000000140D74B80(Message_140D74B80* pMessage);   // 0x0000000140D74B80
struct Vector_0000000140C94D00
{
    Entry_140C94550* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    static void Destroy(Entry_140C94550* pFirst, Entry_140C94550* pLast)
    {
        for (; pFirst != pLast; ++pFirst)
            sub_0000000140D74B80(reinterpret_cast<Message_140D74B80*>(pFirst));
    }
    void EraseTail(Entry_140C94550* pFirst, Entry_140C94550* pLast)
    {
        if (pFirst != pLast)
        {
            Entry_140C94550* pEnd = pData + nSize;
            for (; pLast != pEnd; ++pFirst, ++pLast)
                *pFirst = *pLast;
            Destroy(pFirst, pEnd);
            nSize = pFirst - pData;
        }
    }
    void sub_0000000140C94D00(unsigned long long nRequired);   // 0x0000000140C94D00
    void sub_0000000140C94550(unsigned long long nNewSize);
};
// Resizes the vector: destroys the tail, or grows it and value-initialises the new messages.
// 0x0000000140C94550
void Vector_0000000140C94D00::sub_0000000140C94550(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
    {
        EraseTail(pData + nNewSize, pData + nSize);
    }
    else if (nNewSize > nSize)
    {
        sub_0000000140C94D00(nNewSize);
        for (Entry_140C94550 *p = pData + nSize, *pEnd = pData + nNewSize; p != pEnd; ++p)
            new (p) Entry_140C94550();
        nSize = nNewSize;
    }
}
