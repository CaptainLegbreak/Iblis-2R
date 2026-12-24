// 0x00000001410A2D10  grows an array of channel-type messages (protobuf, 0x68 bytes each)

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

extern const char g_00000001416E1330[];   // 0x00000001416E1330
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// GetEmptyString(): makes sure the shared empty string exists.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// A repeated scalar field: its sizes and its storage.
struct RepeatedField_1410A2D10
{
    void* elements_;            // 0x00
    int current_size_;          // 0x08
    int total_size_;            // 0x0C
    unsigned char pad10[0x8];

    RepeatedField_1410A2D10() : elements_(0), current_size_(0), total_size_(0) {}
};

// A repeated message field.
struct RepeatedPtrField_1410A2D10
{
    void** elements_;           // 0x00
    int current_size_;          // 0x08
    int allocated_size_;        // 0x0C
    int total_size_;            // 0x10

    RepeatedPtrField_1410A2D10() : elements_(0), current_size_(0), allocated_size_(0), total_size_(0) {}
};

// A generated protobuf message, 0x68 bytes (channel_types.pb.cc).
struct Message_000000014111BC80
{
    const void* pVtbl;                          // 0x00
    void* _internal_metadata_;                  // 0x08
    unsigned int _has_bits_[1];                 // 0x10
    int _cached_size_;                          // 0x14
    void* f_18;                                 // 0x18
    ProtoString_14132B2C0* f_20;                // 0x20
    ProtoString_14132B2C0* f_28;                // 0x28
    RepeatedField_1410A2D10 f_30;               // 0x30
    RepeatedPtrField_1410A2D10 f_48;            // 0x48
    unsigned long long f_60;                    // 0x60

    // The copy constructor: a default message, then everything merged in from the source.
    Message_000000014111BC80(const Message_000000014111BC80& from)
        : pVtbl(g_00000001416E1330), _internal_metadata_(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        _cached_size_ = 0;
        f_20 = pEmpty;
        f_28 = pEmpty;
        f_18 = 0;
        f_60 = 0;
        memset(_has_bits_, 0, sizeof(_has_bits_));
        MergeFrom(from);
    }
    void MergeFrom(const Message_000000014111BC80& from);   // 0x000000014111BC80
    void Destroy()
    {
        (*(void (**)(Message_000000014111BC80*, int))pVtbl)(this, 0);
    }
};

// An array of messages; the top bit of the capacity marks storage it does not own.
struct MessageArray_1410A2D10
{
    Message_000000014111BC80* pData;           // 0x00
    unsigned long long nCount;                 // 0x08
    unsigned long long nCapacity : 63;         // 0x10
    unsigned long long bBorrowed : 1;
};

// Grows the array to hold at least nMinimum messages (half again as many when that is more), copying them into new
// storage, destroying the old ones and freeing the old storage when it was owned.
// 0x00000001410A2D10
void sub_00000001410A2D10(MessageArray_1410A2D10* pArray, unsigned long long nMinimum)
{
    if (nMinimum <= pArray->nCapacity)
        return;
    unsigned long long nNew = pArray->nCapacity + (pArray->nCapacity >> 1);
    if (nNew < nMinimum)
        nNew = nMinimum;
    pArray->nCapacity = nNew;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    Message_000000014111BC80* pNewData = (Message_000000014111BC80*)pfnAlloc(pAllocator, nNew * sizeof(Message_000000014111BC80), 16);
    Message_000000014111BC80* pTo = pNewData;
    Message_000000014111BC80* pLast = pArray->pData + pArray->nCount;
    for (Message_000000014111BC80* p = pArray->pData; p != pLast; ++pTo, ++p)
        new (pTo) Message_000000014111BC80(*p);
    pLast = pArray->pData + pArray->nCount;
    for (Message_000000014111BC80* p = pArray->pData; p != pLast; ++p)
        p->Destroy();
    if (!pArray->bBorrowed)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    pArray->pData = pNewData;
    pArray->bBorrowed = 0;
}
