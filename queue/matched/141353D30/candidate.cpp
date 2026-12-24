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

inline const unsigned long long& Min_141353D30(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_141353D30 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_141353D30
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_141353D30()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_141353D30(const String_141353D30& tOther);
    explicit String_141353D30(NoInit_141353D30) {}
    ~String_141353D30()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    int Compare(const String_141353D30& tOther) const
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
class MessageLite_141353D30
{
public:
    MessageLite_141353D30() {}
    ~MessageLite_141353D30() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_141353D30 GetTypeName() const = 0;
};
struct SubMessage_141353D30
{
    virtual ~SubMessage_141353D30();
};
class IProvider;
extern IProvider* GameMatchmakeResponse_default_instance_;   // 0x0000000141D21580

// The generated response message.
class IProvider : public MessageLite_141353D30   // vtable 0x000000014171A268
{
public:
    IProvider() { SharedCtor(); }
    void SharedCtor()
    {
        nCachedSize = 0;
        pField38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~IProvider()
    {
        if (this != GameMatchmakeResponse_default_instance_)
            delete pField38;
    }
    void* Destroy(unsigned int nFlags) override;   // 0x000000014134FAA0
    String_141353D30 GetTypeName() const override;   // 0x00000001413501B0

    String_141353D30 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    SubMessage_141353D30* pField38;        // 0x38
};
struct MessageVtbl_141353D30
{
    void* pfnDestroy;
    String_141353D30* (*pfnGetTypeName)(const MessageLite_141353D30* pThis, String_141353D30* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_141353D30& NameOf_141353D30(const MessageLite_141353D30& tMessage, String_141353D30&& tResult)
{
    const MessageVtbl_141353D30* const pVtbl = *reinterpret_cast<const MessageVtbl_141353D30* const*>(&tMessage);
    String_141353D30* (*const pfnGetTypeName)(const MessageLite_141353D30*, String_141353D30*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_141353D30& NameDirect_141353D30(const MessageLite_141353D30& tMessage, String_141353D30&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_141353D30* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_141353D30(const String_141353D30& tLeft, const String_141353D30& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_141353D30(const MessageLite_141353D30& tLeft, const MessageLite_141353D30& tRight)
{
    return Compare_141353D30(NameOf_141353D30(tLeft, String_141353D30(NoInit_141353D30())), NameDirect_141353D30(tRight, String_141353D30(NoInit_141353D30()))) == 0;
}

struct Status_141353D30
{
    int nSystem;
    int nCode;
    Status_141353D30() {}
    Status_141353D30(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_141353D30
{
    virtual void Slot0();
    virtual void Invoke(const Status_141353D30& tStatus, const MessageLite_141353D30& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_141353D30
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_141353D30* Get() { return bOnHeap ? (Functor_141353D30*)(nTagged & ~1ull) : (Functor_141353D30*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_141353D30& tStatus, const MessageLite_141353D30& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x0000000141353D30
void sub_0000000141353D30(Callback_141353D30* pCallback, Status_141353D30 tStatus, const MessageLite_141353D30* pResponse)
{
    if (pCallback->IsEmpty())
        sub_000000014130A780("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_141353D30(*pResponse, IProvider()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_141353D30(0, 2), IProvider());
    }
}
