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

struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

// protobuf's GetEmptyString: makes sure the shared empty string exists and returns it.
inline ProtoString_1413B9650* GetEmptyString()
{
    ::google::protobuf::internal::GetEmptyString();
    return g_0000000141DEAF58;
}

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

extern const char g_00000001417E1810[];   // 0x00000001417E1810

// A generated protobuf (2.x) message.
struct Message_0000000141229E60
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18
    ProtoString_1413B9650* f_20;            // 0x20
    unsigned long long f_28;                // 0x28
    unsigned long long f_30;                // 0x30

    Message_0000000141229E60() : pVtbl(g_00000001417E1810)
    {
        SharedCtor();
    }
    Message_0000000141229E60(const Message_0000000141229E60& tFrom) : pVtbl(g_00000001417E1810)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    void SharedCtor()
    {
        ProtoString_1413B9650* pEmpty = GetEmptyString();
        _cached_size_ = 0;
        f_20 = pEmpty;
        f_18 = 0;
        f_28 = 0;
        f_30 = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_0000000141229E60& from);   // 0x0000000141229E60
    void Destroy() { (*(void (***)(Message_0000000141229E60*, unsigned int))this)[0](this, 0); }
};

struct Vector_00000001410F9520
{
    Message_0000000141229E60* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired messages: copies them into a new block, then destroys the old ones.
// 0x00000001410F9520
void Vector_00000001410F9520::Reserve(unsigned long long nRequired)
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
        Message_0000000141229E60* pNew = (Message_0000000141229E60*)pfnAllocate(pAllocator, nNew * sizeof(Message_0000000141229E60), 16);
        Message_0000000141229E60* pOut = pNew;
        Message_0000000141229E60* pEnd = pData + nSize;
        for (Message_0000000141229E60* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Message_0000000141229E60(*p);
        pEnd = pData + nSize;
        for (Message_0000000141229E60* p = pData; p != pEnd; ++p)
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
