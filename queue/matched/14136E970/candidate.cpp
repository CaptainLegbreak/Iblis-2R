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
extern "C" int memcmp(const void*, const void*, unsigned long long);
#pragma intrinsic(memcmp)

inline const unsigned long long& Min_14136E970(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_14136E970 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_14136E970
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_14136E970()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_14136E970(const String_14136E970& tOther);
    explicit String_14136E970(NoInit_14136E970) {}
    ~String_14136E970()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    int Compare(const String_14136E970& tOther) const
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
class MessageLite_14136E970
{
public:
    MessageLite_14136E970() {}
    ~MessageLite_14136E970() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_14136E970 GetTypeName() const = 0;
};
// The generated response message; its constructor and destructor are out of line.
class Message_14136E970 : public MessageLite_14136E970
{
public:
    Message_14136E970();    // 0x000000014133D380
    ~Message_14136E970();   // 0x000000014133D490
    void* Destroy(unsigned int nFlags) override;
    String_14136E970 GetTypeName() const override;

    unsigned char aBody[0xB0];   // 0x08
};
struct MessageVtbl_14136E970
{
    void* pfnDestroy;
    String_14136E970* (*pfnGetTypeName)(const MessageLite_14136E970* pThis, String_14136E970* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_14136E970& NameOf_14136E970(const MessageLite_14136E970& tMessage, String_14136E970&& tResult)
{
    const MessageVtbl_14136E970* const pVtbl = *reinterpret_cast<const MessageVtbl_14136E970* const*>(&tMessage);
    String_14136E970* (*const pfnGetTypeName)(const MessageLite_14136E970*, String_14136E970*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_14136E970(const String_14136E970& tLeft, const String_14136E970& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_14136E970(const MessageLite_14136E970& tLeft, const MessageLite_14136E970& tRight)
{
    return Compare_14136E970(NameOf_14136E970(tLeft, String_14136E970(NoInit_14136E970())), NameOf_14136E970(tRight, String_14136E970(NoInit_14136E970()))) == 0;
}

struct Status_14136E970
{
    int nSystem;
    int nCode;
    Status_14136E970() {}
    Status_14136E970(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_14136E970
{
    virtual void Slot0();
    virtual void Invoke(const Status_14136E970& tStatus, const MessageLite_14136E970& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_14136E970
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_14136E970* Get() { return bOnHeap ? (Functor_14136E970*)(nTagged & ~1ull) : (Functor_14136E970*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_14136E970& tStatus, const MessageLite_14136E970& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x000000014136E970
void sub_000000014136E970(Callback_14136E970* pCallback, Status_14136E970 tStatus, const MessageLite_14136E970* pResponse)
{
    if (pCallback->IsEmpty())
        sub_000000014130A780("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_14136E970(*pResponse, Message_14136E970()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        const Message_14136E970 tEmpty;
        (*pCallback)(Status_14136E970(0, 2), tEmpty);
    }
}
