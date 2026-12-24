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

inline const unsigned long long& Min_141396E30(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_141396E30 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_141396E30
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_141396E30()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_141396E30(const String_141396E30& tOther);
    explicit String_141396E30(NoInit_141396E30) {}
    ~String_141396E30()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    int Compare(const String_141396E30& tOther) const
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
class MessageLite_141396E30
{
public:
    MessageLite_141396E30() {}
    ~MessageLite_141396E30() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_141396E30 GetTypeName() const = 0;
};
// An empty generated message: unknown fields, no declared ones.
class Message_141396E30 : public MessageLite_141396E30   // vtable 0x0000000141723B98
{
public:
    Message_141396E30() { SharedCtor(); }
    void SharedCtor() { nCachedSize = 0; memset(aHasBits, 0, sizeof(aHasBits)); }
    ~Message_141396E30() {}
    void* Destroy(unsigned int nFlags) override;   // 0x00000001413961D0
    String_141396E30 GetTypeName() const override;   // 0x0000000141396470

    String_141396E30 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
};
struct MessageVtbl_141396E30
{
    void* pfnDestroy;
    String_141396E30* (*pfnGetTypeName)(const MessageLite_141396E30* pThis, String_141396E30* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_141396E30& NameOf_141396E30(const MessageLite_141396E30& tMessage, String_141396E30&& tResult)
{
    const MessageVtbl_141396E30* const pVtbl = *reinterpret_cast<const MessageVtbl_141396E30* const*>(&tMessage);
    String_141396E30* (*const pfnGetTypeName)(const MessageLite_141396E30*, String_141396E30*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_141396E30& NameDirect_141396E30(const MessageLite_141396E30& tMessage, String_141396E30&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_141396E30* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_141396E30(const String_141396E30& tLeft, const String_141396E30& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_141396E30(const MessageLite_141396E30& tLeft, const MessageLite_141396E30& tRight)
{
    return Compare_141396E30(NameOf_141396E30(tLeft, String_141396E30(NoInit_141396E30())), NameDirect_141396E30(tRight, String_141396E30(NoInit_141396E30()))) == 0;
}

struct Status_141396E30
{
    int nSystem;
    int nCode;
    Status_141396E30() {}
    Status_141396E30(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_141396E30
{
    virtual void Slot0();
    virtual void Invoke(const Status_141396E30& tStatus, const MessageLite_141396E30& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_141396E30
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_141396E30* Get() { return bOnHeap ? (Functor_141396E30*)(nTagged & ~1ull) : (Functor_141396E30*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_141396E30& tStatus, const MessageLite_141396E30& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x0000000141396E30
void sub_0000000141396E30(Callback_141396E30* pCallback, Status_141396E30 tStatus, const MessageLite_141396E30* pResponse)
{
    if (pCallback->IsEmpty())
        sub_000000014130A780("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_141396E30(*pResponse, Message_141396E30()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_141396E30(0, 2), Message_141396E30());
    }
}
