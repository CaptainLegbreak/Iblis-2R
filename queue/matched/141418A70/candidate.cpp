struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
__declspec(noreturn) void sub_00000001413995E0(const char* pszExpression, const char* pszFile, int nLine);   // 0x00000001413995E0
// iblis: differs the callee ignores its arguments, but the original passes them
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* memset(void*, int, unsigned long long);
extern "C" int memcmp(const void*, const void*, unsigned long long);
#pragma intrinsic(memcmp, memset)

inline const unsigned long long& Min_141418A70(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_141418A70 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_141418A70
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_141418A70()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_141418A70(const String_141418A70& tOther);
    explicit String_141418A70(NoInit_141418A70) {}
    ~String_141418A70()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    int Compare(const String_141418A70& tOther) const
    {
        const unsigned long long nRight = tOther.nSize;
        const unsigned long long nLeft = nSize;
        const unsigned long long nCount = nRight >= nLeft ? nLeft : nRight;
        if (nCount)
        {
            const int nResult = memcmp(pData, tOther.pData, nCount);
            if (nResult)
                return nResult;
        }
        return (int)nLeft - (int)nRight;
    }
};

// google::protobuf::MessageLite
class MessageLite_141418A70
{
public:
    MessageLite_141418A70() {}
    ~MessageLite_141418A70() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_141418A70 GetTypeName() const = 0;
};
// google::protobuf::RepeatedPtrField
void sub_0000000140724520(struct Array_140724520* pThis);   // 0x0000000140724520
struct RepeatedField_141418A70
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    RepeatedField_141418A70() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
    ~RepeatedField_141418A70() { sub_0000000140724520((struct Array_140724520*)this); }
};

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

// The generated response message.
class Message_141418A70 : public MessageLite_141418A70   // vtable 0x000000014180CA30
{
public:
    Message_141418A70() { SharedCtor(); }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pString50 = g_0000000141DEAF58;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_141418A70();   // 0x0000000141417930
    void* Destroy(unsigned int nFlags) override;   // 0x00000001414178D0
    String_141418A70 GetTypeName() const override;   // 0x00000001414180C0

    String_141418A70 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    RepeatedField_141418A70 t38;           // 0x38
    ProtoString_1413B9650* pString50;        // 0x50
};
struct MessageVtbl_141418A70
{
    void* pfnDestroy;
    String_141418A70* (*pfnGetTypeName)(const MessageLite_141418A70* pThis, String_141418A70* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_141418A70& NameOf_141418A70(const MessageLite_141418A70& tMessage, String_141418A70&& tResult)
{
    const MessageVtbl_141418A70* const pVtbl = *reinterpret_cast<const MessageVtbl_141418A70* const*>(&tMessage);
    String_141418A70* (*const pfnGetTypeName)(const MessageLite_141418A70*, String_141418A70*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_141418A70& NameDirect_141418A70(const MessageLite_141418A70& tMessage, String_141418A70&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_141418A70* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_141418A70(const String_141418A70& tLeft, const String_141418A70& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_141418A70(const MessageLite_141418A70& tLeft, const MessageLite_141418A70& tRight)
{
    return Compare_141418A70(NameOf_141418A70(tLeft, String_141418A70(NoInit_141418A70())), NameDirect_141418A70(tRight, String_141418A70(NoInit_141418A70()))) == 0;
}

struct Status_141418A70
{
    int nSystem;
    int nCode;
    Status_141418A70() {}
    Status_141418A70(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_141418A70
{
    virtual void Slot0();
    virtual void Invoke(const Status_141418A70& tStatus, const MessageLite_141418A70& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_141418A70
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_141418A70* Get() { return bOnHeap ? (Functor_141418A70*)(nTagged & ~1ull) : (Functor_141418A70*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_141418A70& tStatus, const MessageLite_141418A70& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x0000000141418A70
void sub_0000000141418A70(Callback_141418A70* pCallback, Status_141418A70 tStatus, const MessageLite_141418A70* pResponse)
{
    if (pCallback->IsEmpty())
        sub_00000001413995E0("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_141418A70(*pResponse, Message_141418A70()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_141418A70(0, 2), Message_141418A70());
    }
}
