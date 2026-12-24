// 0x0000000141127440  grows an array of channel-type messages (protobuf, 0x68 bytes each)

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

extern const char g_00000001417CE890[];   // 0x00000001417CE890
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// GetEmptyString(): makes sure the shared empty string exists.
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

// A repeated scalar field: its sizes and its storage.
struct RepeatedField_141127440
{
    void* elements_;            // 0x00
    int current_size_;          // 0x08
    int total_size_;            // 0x0C
    unsigned char pad10[0x8];

    RepeatedField_141127440() : elements_(0), current_size_(0), total_size_(0) {}
};

// A repeated message field.
struct RepeatedPtrField_141127440
{
    void** elements_;           // 0x00
    int current_size_;          // 0x08
    int allocated_size_;        // 0x0C
    int total_size_;            // 0x10

    RepeatedPtrField_141127440() : elements_(0), current_size_(0), allocated_size_(0), total_size_(0) {}
};

// A generated protobuf message, 0x68 bytes (channel_types.pb.cc).
struct Message_00000001411A0340
{
    const void* pVtbl;                          // 0x00
    void* _internal_metadata_;                  // 0x08
    unsigned int _has_bits_[1];                 // 0x10
    int _cached_size_;                          // 0x14
    void* f_18;                                 // 0x18
    ProtoString_1413B9650* f_20;                // 0x20
    ProtoString_1413B9650* f_28;                // 0x28
    RepeatedField_141127440 f_30;               // 0x30
    RepeatedPtrField_141127440 f_48;            // 0x48
    unsigned long long f_60;                    // 0x60

    // The copy constructor: a default message, then everything merged in from the source.
    Message_00000001411A0340(const Message_00000001411A0340& from)
        : pVtbl(g_00000001417CE890), _internal_metadata_(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        _cached_size_ = 0;
        f_20 = pEmpty;
        f_28 = pEmpty;
        f_18 = 0;
        f_60 = 0;
        memset(_has_bits_, 0, sizeof(_has_bits_));
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001411A0340& from);   // 0x00000001411A0340
    void Destroy()
    {
        (*(void (**)(Message_00000001411A0340*, int))pVtbl)(this, 0);
    }
};

// An array of messages; the top bit of the capacity marks storage it does not own.
struct MessageArray_141127440
{
    Message_00000001411A0340* pData;           // 0x00
    unsigned long long nCount;                 // 0x08
    unsigned long long nCapacity : 63;         // 0x10
    unsigned long long bBorrowed : 1;
};

// Grows the array to hold at least nMinimum messages (half again as many when that is more), copying them into new
// storage, destroying the old ones and freeing the old storage when it was owned.
// 0x0000000141127440
void sub_0000000141127440(MessageArray_141127440* pArray, unsigned long long nMinimum)
{
    if (nMinimum <= pArray->nCapacity)
        return;
    unsigned long long nNew = pArray->nCapacity + (pArray->nCapacity >> 1);
    if (nNew < nMinimum)
        nNew = nMinimum;
    pArray->nCapacity = nNew;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    Message_00000001411A0340* pNewData = (Message_00000001411A0340*)pfnAlloc(pAllocator, nNew * sizeof(Message_00000001411A0340), 16);
    Message_00000001411A0340* pTo = pNewData;
    Message_00000001411A0340* pLast = pArray->pData + pArray->nCount;
    for (Message_00000001411A0340* p = pArray->pData; p != pLast; ++pTo, ++p)
        new (pTo) Message_00000001411A0340(*p);
    pLast = pArray->pData + pArray->nCount;
    for (Message_00000001411A0340* p = pArray->pData; p != pLast; ++p)
        p->Destroy();
    if (!pArray->bBorrowed)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    pArray->pData = pNewData;
    pArray->bBorrowed = 0;
}
