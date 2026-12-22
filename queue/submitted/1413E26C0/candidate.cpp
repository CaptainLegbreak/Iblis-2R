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

inline const unsigned long long& Min_1413E26C0(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_1413E26C0 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_1413E26C0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_1413E26C0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_1413E26C0(const String_1413E26C0& tOther);
    explicit String_1413E26C0(NoInit_1413E26C0) {}
    ~String_1413E26C0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    int Compare(const String_1413E26C0& tOther) const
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
class MessageLite_1413E26C0
{
public:
    MessageLite_1413E26C0() {}
    ~MessageLite_1413E26C0() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_1413E26C0 GetTypeName() const = 0;
};
struct SubMessage_1413E26C0
{
    virtual ~SubMessage_1413E26C0();
};
class Message_1413E26C0;
extern Message_1413E26C0* g_0000000141E10708;   // 0x0000000141E10708
// iblis: differs it is the message's default instance

// The generated response message.
class Message_1413E26C0 : public MessageLite_1413E26C0   // vtable 0x0000000141807290
{
public:
    Message_1413E26C0() { SharedCtor(); }
    void SharedCtor()
    {
        nCachedSize = 0;
        pField38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_1413E26C0()
    {
        if (this != g_0000000141E10708)
            delete pField38;
    }
    void* Destroy(unsigned int nFlags) override;   // 0x00000001413DE420
    String_1413E26C0 GetTypeName() const override;   // 0x00000001413DEB30

    String_1413E26C0 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    SubMessage_1413E26C0* pField38;        // 0x38
};
struct MessageVtbl_1413E26C0
{
    void* pfnDestroy;
    String_1413E26C0* (*pfnGetTypeName)(const MessageLite_1413E26C0* pThis, String_1413E26C0* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_1413E26C0& NameOf_1413E26C0(const MessageLite_1413E26C0& tMessage, String_1413E26C0&& tResult)
{
    const MessageVtbl_1413E26C0* const pVtbl = *reinterpret_cast<const MessageVtbl_1413E26C0* const*>(&tMessage);
    String_1413E26C0* (*const pfnGetTypeName)(const MessageLite_1413E26C0*, String_1413E26C0*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_1413E26C0& NameDirect_1413E26C0(const MessageLite_1413E26C0& tMessage, String_1413E26C0&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_1413E26C0* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_1413E26C0(const String_1413E26C0& tLeft, const String_1413E26C0& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_1413E26C0(const MessageLite_1413E26C0& tLeft, const MessageLite_1413E26C0& tRight)
{
    return Compare_1413E26C0(NameOf_1413E26C0(tLeft, String_1413E26C0(NoInit_1413E26C0())), NameDirect_1413E26C0(tRight, String_1413E26C0(NoInit_1413E26C0()))) == 0;
}

struct Status_1413E26C0
{
    int nSystem;
    int nCode;
    Status_1413E26C0() {}
    Status_1413E26C0(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_1413E26C0
{
    virtual void Slot0();
    virtual void Invoke(const Status_1413E26C0& tStatus, const MessageLite_1413E26C0& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_1413E26C0
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_1413E26C0* Get() { return bOnHeap ? (Functor_1413E26C0*)(nTagged & ~1ull) : (Functor_1413E26C0*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_1413E26C0& tStatus, const MessageLite_1413E26C0& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x00000001413E26C0
void sub_00000001413E26C0(Callback_1413E26C0* pCallback, Status_1413E26C0 tStatus, const MessageLite_1413E26C0* pResponse)
{
    if (pCallback->IsEmpty())
        sub_00000001413995E0("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_1413E26C0(*pResponse, Message_1413E26C0()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_1413E26C0(0, 2), Message_1413E26C0());
    }
}
