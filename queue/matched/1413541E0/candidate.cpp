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

inline const unsigned long long& Min_1413541E0(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_1413541E0 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_1413541E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_1413541E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_1413541E0(const String_1413541E0& tOther);
    explicit String_1413541E0(NoInit_1413541E0) {}
    ~String_1413541E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    int Compare(const String_1413541E0& tOther) const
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
class MessageLite_1413541E0
{
public:
    MessageLite_1413541E0() {}
    ~MessageLite_1413541E0() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_1413541E0 GetTypeName() const = 0;
};
// google::protobuf::RepeatedPtrField
void sub_00000001406B4820(struct Array_1406B4820* pThis);   // 0x00000001406B4820
struct RepeatedField_1413541E0
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    RepeatedField_1413541E0() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
    ~RepeatedField_1413541E0() { sub_00000001406B4820((struct Array_1406B4820*)this); }
};

void sub_00000001406D70E0(void* pThis);   // 0x00000001406D70E0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct RepeatedString_1413541E0
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    RepeatedString_1413541E0() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
    ~RepeatedString_1413541E0() { sub_00000001406D70E0(this); }
};

struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// The generated response message.
class Message_1413541E0 : public MessageLite_1413541E0   // vtable 0x000000014171A2C8
{
public:
    __forceinline Message_1413541E0() { SharedCtor(); }
    __forceinline void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_1413541E0() {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141350700
    String_1413541E0 GetTypeName() const override;   // 0x0000000141351080

    String_1413541E0 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    RepeatedField_1413541E0 t38;           // 0x38
    RepeatedString_1413541E0 t50;           // 0x50
};
struct MessageVtbl_1413541E0
{
    void* pfnDestroy;
    String_1413541E0* (*pfnGetTypeName)(const MessageLite_1413541E0* pThis, String_1413541E0* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_1413541E0& NameOf_1413541E0(const MessageLite_1413541E0& tMessage, String_1413541E0&& tResult)
{
    const MessageVtbl_1413541E0* const pVtbl = *reinterpret_cast<const MessageVtbl_1413541E0* const*>(&tMessage);
    String_1413541E0* (*const pfnGetTypeName)(const MessageLite_1413541E0*, String_1413541E0*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_1413541E0& NameDirect_1413541E0(const MessageLite_1413541E0& tMessage, String_1413541E0&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_1413541E0* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_1413541E0(const String_1413541E0& tLeft, const String_1413541E0& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_1413541E0(const MessageLite_1413541E0& tLeft, const MessageLite_1413541E0& tRight)
{
    return Compare_1413541E0(NameOf_1413541E0(tLeft, String_1413541E0(NoInit_1413541E0())), NameDirect_1413541E0(tRight, String_1413541E0(NoInit_1413541E0()))) == 0;
}

struct Status_1413541E0
{
    int nSystem;
    int nCode;
    Status_1413541E0() {}
    Status_1413541E0(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_1413541E0
{
    virtual void Slot0();
    virtual void Invoke(const Status_1413541E0& tStatus, const MessageLite_1413541E0& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_1413541E0
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_1413541E0* Get() { return bOnHeap ? (Functor_1413541E0*)(nTagged & ~1ull) : (Functor_1413541E0*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_1413541E0& tStatus, const MessageLite_1413541E0& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x00000001413541E0
void sub_00000001413541E0(Callback_1413541E0* pCallback, Status_1413541E0 tStatus, const MessageLite_1413541E0* pResponse)
{
    if (pCallback->IsEmpty())
        sub_000000014130A780("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_1413541E0(*pResponse, Message_1413541E0()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_1413541E0(0, 2), Message_1413541E0());
    }
}
