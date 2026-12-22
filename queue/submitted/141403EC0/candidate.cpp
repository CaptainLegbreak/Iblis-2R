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

inline const unsigned long long& Min_141403EC0(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_141403EC0 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_141403EC0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_141403EC0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_141403EC0(const String_141403EC0& tOther);
    explicit String_141403EC0(NoInit_141403EC0) {}
    ~String_141403EC0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    int Compare(const String_141403EC0& tOther) const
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
class MessageLite_141403EC0
{
public:
    MessageLite_141403EC0() {}
    ~MessageLite_141403EC0() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_141403EC0 GetTypeName() const = 0;
};
// The generated response message.
class Message_141403EC0 : public MessageLite_141403EC0   // vtable 0x000000014180BBD8
{
public:
    Message_141403EC0() { SharedCtor(); }
    void SharedCtor()
    {
        nCachedSize = 0;
        pField38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_141403EC0() {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141408F70
    String_141403EC0 GetTypeName() const override;   // 0x0000000141409220

    String_141403EC0 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    void* pField38;        // 0x38
};
struct MessageVtbl_141403EC0
{
    void* pfnDestroy;
    String_141403EC0* (*pfnGetTypeName)(const MessageLite_141403EC0* pThis, String_141403EC0* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_141403EC0& NameOf_141403EC0(const MessageLite_141403EC0& tMessage, String_141403EC0&& tResult)
{
    const MessageVtbl_141403EC0* const pVtbl = *reinterpret_cast<const MessageVtbl_141403EC0* const*>(&tMessage);
    String_141403EC0* (*const pfnGetTypeName)(const MessageLite_141403EC0*, String_141403EC0*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_141403EC0& NameDirect_141403EC0(const MessageLite_141403EC0& tMessage, String_141403EC0&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_141403EC0* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_141403EC0(const String_141403EC0& tLeft, const String_141403EC0& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_141403EC0(const MessageLite_141403EC0& tLeft, const MessageLite_141403EC0& tRight)
{
    return Compare_141403EC0(NameOf_141403EC0(tLeft, String_141403EC0(NoInit_141403EC0())), NameDirect_141403EC0(tRight, String_141403EC0(NoInit_141403EC0()))) == 0;
}

struct Status_141403EC0
{
    int nSystem;
    int nCode;
    Status_141403EC0() {}
    Status_141403EC0(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_141403EC0
{
    virtual void Slot0();
    virtual void Invoke(const Status_141403EC0& tStatus, const MessageLite_141403EC0& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_141403EC0
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_141403EC0* Get() { return bOnHeap ? (Functor_141403EC0*)(nTagged & ~1ull) : (Functor_141403EC0*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_141403EC0& tStatus, const MessageLite_141403EC0& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x0000000141403EC0
void sub_0000000141403EC0(Callback_141403EC0* pCallback, Status_141403EC0 tStatus, const MessageLite_141403EC0* pResponse)
{
    if (pCallback->IsEmpty())
        sub_00000001413995E0("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_141403EC0(*pResponse, Message_141403EC0()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_141403EC0(0, 2), Message_141403EC0());
    }
}
