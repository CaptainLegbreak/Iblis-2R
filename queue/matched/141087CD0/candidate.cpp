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

extern const char g_00000001416E16D0[];   // 0x00000001416E16D0

// A generated protobuf (2.x) message.
struct Message_0000000141126600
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

    Message_0000000141126600() : pVtbl(g_00000001416E16D0)
    {
        SharedCtor();
    }
    __forceinline Message_0000000141126600(const Message_0000000141126600& tFrom) : pVtbl(g_00000001416E16D0)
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
    void MergeFrom(const Message_0000000141126600& from);   // 0x0000000141126600
    void Destroy() { (*(void (***)(Message_0000000141126600*, unsigned int))this)[0](this, 0); }
};

struct Entries_14108AA90
{
    Message_0000000141126600* pData;                  // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

struct Vector_0000000141087F10
{
    void Reserve(unsigned long long nRequired);   // 0x0000000141087F10
};
struct Info_14108AA90;

// Appends a copy of the message; a message that lives in this vector is found again after the storage grows.
// 0x0000000141087CD0
void sub_0000000141087CD0(Entries_14108AA90* pEntries, const Info_14108AA90* pInfo)
{
    const Message_0000000141126600& tValue = *(const Message_0000000141126600*)pInfo;
    unsigned long long nIndex = &tValue - pEntries->pData;
    if (pEntries->nCount == pEntries->nCapacity)
        ((Vector_0000000141087F10*)pEntries)->Reserve(pEntries->nCapacity + 1);
    Message_0000000141126600* p = pEntries->pData + pEntries->nCount;
    if (nIndex < pEntries->nCount)
        new (p) Message_0000000141126600(pEntries->pData[nIndex]);
    else
        new (p) Message_0000000141126600(tValue);
    ++pEntries->nCount;
}
