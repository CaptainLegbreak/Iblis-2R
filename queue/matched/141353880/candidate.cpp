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

inline const unsigned long long& Min_141353880(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_141353880 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_141353880
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_141353880()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_141353880(const String_141353880& tOther);
    explicit String_141353880(NoInit_141353880) {}
    ~String_141353880()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    int Compare(const String_141353880& tOther) const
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
class MessageLite_141353880
{
public:
    MessageLite_141353880() {}
    ~MessageLite_141353880() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_141353880 GetTypeName() const = 0;
};
// google::protobuf::RepeatedPtrField
void sub_00000001406B4820(struct Array_1406B4820* pThis);   // 0x00000001406B4820
struct RepeatedField_141353880
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    RepeatedField_141353880() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
    ~RepeatedField_141353880() { sub_00000001406B4820((struct Array_1406B4820*)this); }
};

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// The generated response message.
class Message_141353880 : public MessageLite_141353880   // vtable 0x000000014171A328
{
public:
    Message_141353880() { SharedCtor(); }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pString38 = g_0000000141CFBD30;
        pString40 = g_0000000141CFBD30;
        pField48 = nullptr;
        pString50 = g_0000000141CFBD30;
        pField58 = nullptr;
        nField78 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_141353880();   // 0x000000014134D410
    void* Destroy(unsigned int nFlags) override;   // 0x000000014134D3B0
    String_141353880 GetTypeName() const override;   // 0x000000014134E600

    String_141353880 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    ProtoString_14132B2C0* pString38;        // 0x38
    ProtoString_14132B2C0* pString40;        // 0x40
    void* pField48;        // 0x48
    ProtoString_14132B2C0* pString50;        // 0x50
    void* pField58;        // 0x58
    RepeatedField_141353880 t60;           // 0x60
    int nField78;        // 0x78
};
struct MessageVtbl_141353880
{
    void* pfnDestroy;
    String_141353880* (*pfnGetTypeName)(const MessageLite_141353880* pThis, String_141353880* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_141353880& NameOf_141353880(const MessageLite_141353880& tMessage, String_141353880&& tResult)
{
    const MessageVtbl_141353880* const pVtbl = *reinterpret_cast<const MessageVtbl_141353880* const*>(&tMessage);
    String_141353880* (*const pfnGetTypeName)(const MessageLite_141353880*, String_141353880*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_141353880& NameDirect_141353880(const MessageLite_141353880& tMessage, String_141353880&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_141353880* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_141353880(const String_141353880& tLeft, const String_141353880& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_141353880(const MessageLite_141353880& tLeft, const MessageLite_141353880& tRight)
{
    return Compare_141353880(NameOf_141353880(tLeft, String_141353880(NoInit_141353880())), NameDirect_141353880(tRight, String_141353880(NoInit_141353880()))) == 0;
}

struct Status_141353880
{
    int nSystem;
    int nCode;
    Status_141353880() {}
    Status_141353880(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_141353880
{
    virtual void Slot0();
    virtual void Invoke(const Status_141353880& tStatus, const MessageLite_141353880& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_141353880
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_141353880* Get() { return bOnHeap ? (Functor_141353880*)(nTagged & ~1ull) : (Functor_141353880*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_141353880& tStatus, const MessageLite_141353880& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x0000000141353880
void sub_0000000141353880(Callback_141353880* pCallback, Status_141353880 tStatus, const MessageLite_141353880* pResponse)
{
    if (pCallback->IsEmpty())
        sub_000000014130A780("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_141353880(*pResponse, Message_141353880()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_141353880(0, 2), Message_141353880());
    }
}
