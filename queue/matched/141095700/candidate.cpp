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

struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// protobuf's GetEmptyString: makes sure the shared empty string exists and returns it.
inline ProtoString_14132B2C0* GetEmptyString()
{
    ::google::protobuf::internal::GetEmptyString();
    return g_0000000141CFBD30;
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

extern const char g_00000001416E7D88[];   // 0x00000001416E7D88

// A generated protobuf (2.x) message.
struct Message_00000001411529D0
{
    const void* pVtbl;                      // 0x00
    UnknownFieldSet_Message tUnknown;       // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    unsigned long long f_18;                // 0x18
    ProtoString_14132B2C0* f_20;            // 0x20
    ProtoString_14132B2C0* f_28;            // 0x28
    RepeatedField_Message f_30;             // 0x30
    unsigned long long f_48;                // 0x48
    unsigned int f_50;                      // 0x50

    Message_00000001411529D0() : pVtbl(g_00000001416E7D88)
    {
        SharedCtor();
    }
    Message_00000001411529D0(const Message_00000001411529D0& tFrom) : pVtbl(g_00000001416E7D88)
    {
        SharedCtor();
        MergeFrom(tFrom);
    }
    void SharedCtor()
    {
        ProtoString_14132B2C0* pEmpty = GetEmptyString();
        _cached_size_ = 0;
        f_20 = pEmpty;
        f_28 = pEmpty;
        f_18 = 0;
        f_50 = 0;
        f_48 = 0;
        ::memset(_has_bits_, 0, sizeof(_has_bits_));
    }
    void MergeFrom(const Message_00000001411529D0& from);   // 0x00000001411529D0
    void Destroy() { (*(void (***)(Message_00000001411529D0*, unsigned int))this)[0](this, 0); }
};

struct Vector_0000000141095700
{
    Message_00000001411529D0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired messages: copies them into a new block, then destroys the old ones.
// 0x0000000141095700
void Vector_0000000141095700::Reserve(unsigned long long nRequired)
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
        Message_00000001411529D0* pNew = (Message_00000001411529D0*)pfnAllocate(pAllocator, nNew * sizeof(Message_00000001411529D0), 16);
        Message_00000001411529D0* pOut = pNew;
        Message_00000001411529D0* pEnd = pData + nSize;
        for (Message_00000001411529D0* p = pData; p != pEnd; ++p, ++pOut)
            new (pOut) Message_00000001411529D0(*p);
        pEnd = pData + nSize;
        for (Message_00000001411529D0* p = pData; p != pEnd; ++p)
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
