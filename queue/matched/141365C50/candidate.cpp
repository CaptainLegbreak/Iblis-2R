struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
__declspec(noreturn) void sub_000000014130A780(const char* pszExpression, const char* pszFile, int nLine);   // 0x000000014130A780
// iblis: differs the callee ignores its arguments, but the original passes them
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* memset(void*, int, unsigned long long);
extern "C" int memcmp(const void*, const void*, unsigned long long);
#pragma intrinsic(memcmp, memset)

inline const unsigned long long& Min_141365C50(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_141365C50 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_141365C50
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_141365C50()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_141365C50(const String_141365C50& tOther);
    explicit String_141365C50(NoInit_141365C50) {}
    ~String_141365C50()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    int Compare(const String_141365C50& tOther) const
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
class MessageLite_141365C50
{
public:
    MessageLite_141365C50() {}
    ~MessageLite_141365C50() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_141365C50 GetTypeName() const = 0;
};
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// The generated response message.
class Message_141365C50 : public MessageLite_141365C50   // vtable 0x000000014171C9D8
{
public:
    Message_141365C50() { SharedCtor(); }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pString38 = g_0000000141CFBD30;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_141365C50();   // 0x00000001413654F0
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141365490
    String_141365C50 GetTypeName() const override;   // 0x0000000141365850

    String_141365C50 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    ProtoString_14132B2C0* pString38;        // 0x38
};
struct MessageVtbl_141365C50
{
    void* pfnDestroy;
    String_141365C50* (*pfnGetTypeName)(const MessageLite_141365C50* pThis, String_141365C50* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_141365C50& NameOf_141365C50(const MessageLite_141365C50& tMessage, String_141365C50&& tResult)
{
    const MessageVtbl_141365C50* const pVtbl = *reinterpret_cast<const MessageVtbl_141365C50* const*>(&tMessage);
    String_141365C50* (*const pfnGetTypeName)(const MessageLite_141365C50*, String_141365C50*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_141365C50& NameDirect_141365C50(const MessageLite_141365C50& tMessage, String_141365C50&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_141365C50* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_141365C50(const String_141365C50& tLeft, const String_141365C50& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_141365C50(const MessageLite_141365C50& tLeft, const MessageLite_141365C50& tRight)
{
    return Compare_141365C50(NameOf_141365C50(tLeft, String_141365C50(NoInit_141365C50())), NameDirect_141365C50(tRight, String_141365C50(NoInit_141365C50()))) == 0;
}

struct Status_141365C50
{
    int nSystem;
    int nCode;
    Status_141365C50() {}
    Status_141365C50(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_141365C50
{
    virtual void Slot0();
    virtual void Invoke(const Status_141365C50& tStatus, const MessageLite_141365C50& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_141365C50
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_141365C50* Get() { return bOnHeap ? (Functor_141365C50*)(nTagged & ~1ull) : (Functor_141365C50*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_141365C50& tStatus, const MessageLite_141365C50& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x0000000141365C50
void sub_0000000141365C50(Callback_141365C50* pCallback, Status_141365C50 tStatus, const MessageLite_141365C50* pResponse)
{
    if (pCallback->IsEmpty())
        sub_000000014130A780("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_141365C50(*pResponse, Message_141365C50()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_141365C50(0, 2), Message_141365C50());
    }
}
