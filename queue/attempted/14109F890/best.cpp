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

extern const char g_00000001416E8508[];   // 0x00000001416E8508

// A generated protobuf (2.x) message.
struct Message_0000000141157160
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
    unsigned int f_50;                      // 0x50

    Message_0000000141157160() : pVtbl(g_00000001416E8508)
    {
        SharedCtor();
    }
    Message_0000000141157160(const Message_0000000141157160& tFrom) : pVtbl(g_00000001416E8508)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    void SharedCtor()
    {
        _cached_size_ = 0;
        f_18 = 0;
        f_50 = 0;
        f_38 = 0;
        f_40 = 0;
        f_48 = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_0000000141157160& from);   // 0x0000000141157160
    void Destroy() { (*(void (***)(Message_0000000141157160*, unsigned int))this)[0](this, 0); }
};

struct Vector_00000001410A08C0
{
    Message_0000000141157160* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x00000001410A08C0

    Message_0000000141157160* Begin() { return pData; }
    Message_0000000141157160* End() { return pData + nSize; }

    void PushBack(const Message_0000000141157160& tItem)
    {
        long long nIndex = &tItem - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Message_0000000141157160* pSlot = new (pData + nSize) Message_0000000141157160();
        pSlot->MergeFrom((unsigned long long)nIndex < nSize ? pData[nIndex] : tItem);
        ++nSize;
    }
};

struct Owner_000000014109F890
{
    char unk0x00[0x78];
    Vector_00000001410A08C0 tMessages;      // 0x78
};

// Adds a copy of the message unless one with the same id (+0x18) is already there.
// 0x000000014109F890
void sub_000000014109F890(Owner_000000014109F890* pThis, const Message_0000000141157160* pItem)
{
    Vector_00000001410A08C0& tMessages = pThis->tMessages;
    Message_0000000141157160* p = tMessages.Begin();
    Message_0000000141157160* pEnd = tMessages.End();
    while (p != pEnd)
    {
        if (p->f_18 == pItem->f_18)
            goto found;
        ++p;
    }
found:
    if (p == tMessages.End())
        tMessages.PushBack(*pItem);
}
