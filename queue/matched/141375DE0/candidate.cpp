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

inline const unsigned long long& Min_141375DE0(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_141375DE0 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_141375DE0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_141375DE0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_141375DE0(const String_141375DE0& tOther);
    explicit String_141375DE0(NoInit_141375DE0) {}
    ~String_141375DE0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    int Compare(const String_141375DE0& tOther) const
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
class MessageLite_141375DE0
{
public:
    MessageLite_141375DE0() {}
    ~MessageLite_141375DE0() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_141375DE0 GetTypeName() const = 0;
};
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// The generated response message.
class Message_141375DE0 : public MessageLite_141375DE0   // vtable 0x000000014171EC50
{
public:
    Message_141375DE0() { SharedCtor(); }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pString38 = g_0000000141CFBD30;
        bField48 = false;
        pField40 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_141375DE0();   // 0x000000014137C5B0
    void* Destroy(unsigned int nFlags) override;   // 0x000000014137C550
    String_141375DE0 GetTypeName() const override;   // 0x000000014137CD20

    String_141375DE0 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    ProtoString_14132B2C0* pString38;       // 0x38
    void* pField40;                         // 0x40
    bool bField48;                          // 0x48
};
struct MessageVtbl_141375DE0
{
    void* pfnDestroy;
    String_141375DE0* (*pfnGetTypeName)(const MessageLite_141375DE0* pThis, String_141375DE0* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_141375DE0& NameOf_141375DE0(const MessageLite_141375DE0& tMessage, String_141375DE0&& tResult)
{
    const MessageVtbl_141375DE0* const pVtbl = *reinterpret_cast<const MessageVtbl_141375DE0* const*>(&tMessage);
    String_141375DE0* (*const pfnGetTypeName)(const MessageLite_141375DE0*, String_141375DE0*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_141375DE0& NameDirect_141375DE0(const MessageLite_141375DE0& tMessage, String_141375DE0&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_141375DE0* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_141375DE0(const String_141375DE0& tLeft, const String_141375DE0& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_141375DE0(const MessageLite_141375DE0& tLeft, const MessageLite_141375DE0& tRight)
{
    return Compare_141375DE0(NameOf_141375DE0(tLeft, String_141375DE0(NoInit_141375DE0())), NameDirect_141375DE0(tRight, String_141375DE0(NoInit_141375DE0()))) == 0;
}

struct Status_141375DE0
{
    int nSystem;
    int nCode;
    Status_141375DE0() {}
    Status_141375DE0(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_141375DE0
{
    virtual void Slot0();
    virtual void Invoke(const Status_141375DE0& tStatus, const MessageLite_141375DE0& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_141375DE0
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_141375DE0* Get() { return bOnHeap ? (Functor_141375DE0*)(nTagged & ~1ull) : (Functor_141375DE0*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_141375DE0& tStatus, const MessageLite_141375DE0& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x0000000141375DE0
void sub_0000000141375DE0(Callback_141375DE0* pCallback, Status_141375DE0 tStatus, const MessageLite_141375DE0* pResponse)
{
    if (pCallback->IsEmpty())
        sub_000000014130A780("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_141375DE0(*pResponse, Message_141375DE0()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_141375DE0(0, 2), Message_141375DE0());
    }
}
