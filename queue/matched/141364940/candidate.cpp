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

inline const unsigned long long& Min_141364940(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_141364940 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_141364940
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_141364940()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_141364940(const String_141364940& tOther);
    explicit String_141364940(NoInit_141364940) {}
    ~String_141364940()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    int Compare(const String_141364940& tOther) const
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
class MessageLite_141364940
{
public:
    MessageLite_141364940() {}
    ~MessageLite_141364940() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_141364940 GetTypeName() const = 0;
};
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// The generated response message.
class Message_141364940 : public MessageLite_141364940   // vtable 0x000000014171C738
{
public:
    Message_141364940() { SharedCtor(); }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pField38 = nullptr;
        pString40 = g_0000000141CFBD30;
        pString48 = g_0000000141CFBD30;
        pField50 = nullptr;
        bField5C = false;
        bField5D = false;
        nField58 = 0;
        pString60 = g_0000000141CFBD30;
        nField68 = 0;
        bField5E = false;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_141364940();   // 0x00000001413634B0
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141363450
    String_141364940 GetTypeName() const override;   // 0x0000000141364540

    String_141364940 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    void* pField38;        // 0x38
    ProtoString_14132B2C0* pString40;        // 0x40
    ProtoString_14132B2C0* pString48;        // 0x48
    void* pField50;        // 0x50
    int nField58;        // 0x58
    bool bField5C;        // 0x5C
    bool bField5D;        // 0x5D
    bool bField5E;        // 0x5E
    char unk0x5F[1];
    ProtoString_14132B2C0* pString60;        // 0x60
    int nField68;        // 0x68
};
struct MessageVtbl_141364940
{
    void* pfnDestroy;
    String_141364940* (*pfnGetTypeName)(const MessageLite_141364940* pThis, String_141364940* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_141364940& NameOf_141364940(const MessageLite_141364940& tMessage, String_141364940&& tResult)
{
    const MessageVtbl_141364940* const pVtbl = *reinterpret_cast<const MessageVtbl_141364940* const*>(&tMessage);
    String_141364940* (*const pfnGetTypeName)(const MessageLite_141364940*, String_141364940*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_141364940& NameDirect_141364940(const MessageLite_141364940& tMessage, String_141364940&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_141364940* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_141364940(const String_141364940& tLeft, const String_141364940& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_141364940(const MessageLite_141364940& tLeft, const MessageLite_141364940& tRight)
{
    return Compare_141364940(NameOf_141364940(tLeft, String_141364940(NoInit_141364940())), NameDirect_141364940(tRight, String_141364940(NoInit_141364940()))) == 0;
}

struct Status_141364940
{
    int nSystem;
    int nCode;
    Status_141364940() {}
    Status_141364940(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_141364940
{
    virtual void Slot0();
    virtual void Invoke(const Status_141364940& tStatus, const MessageLite_141364940& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_141364940
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_141364940* Get() { return bOnHeap ? (Functor_141364940*)(nTagged & ~1ull) : (Functor_141364940*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_141364940& tStatus, const MessageLite_141364940& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x0000000141364940
void sub_0000000141364940(Callback_141364940* pCallback, Status_141364940 tStatus, const MessageLite_141364940* pResponse)
{
    if (pCallback->IsEmpty())
        sub_000000014130A780("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_141364940(*pResponse, Message_141364940()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_141364940(0, 2), Message_141364940());
    }
}
