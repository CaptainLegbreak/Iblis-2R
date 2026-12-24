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

inline const unsigned long long& Min_14135E120(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_14135E120 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_14135E120
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_14135E120()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_14135E120(const String_14135E120& tOther);
    explicit String_14135E120(NoInit_14135E120) {}
    ~String_14135E120()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    int Compare(const String_14135E120& tOther) const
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
class MessageLite_14135E120
{
public:
    MessageLite_14135E120() {}
    ~MessageLite_14135E120() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_14135E120 GetTypeName() const = 0;
};
// The generated response message.
class Message_14135E120 : public MessageLite_14135E120   // vtable 0x000000014171BB78
{
public:
    Message_14135E120() { SharedCtor(); }
    void SharedCtor()
    {
        nCachedSize = 0;
        pField38 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_14135E120() {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141357860
    String_14135E120 GetTypeName() const override;   // 0x0000000141357B10

    String_14135E120 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    void* pField38;        // 0x38
};
struct MessageVtbl_14135E120
{
    void* pfnDestroy;
    String_14135E120* (*pfnGetTypeName)(const MessageLite_14135E120* pThis, String_14135E120* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_14135E120& NameOf_14135E120(const MessageLite_14135E120& tMessage, String_14135E120&& tResult)
{
    const MessageVtbl_14135E120* const pVtbl = *reinterpret_cast<const MessageVtbl_14135E120* const*>(&tMessage);
    String_14135E120* (*const pfnGetTypeName)(const MessageLite_14135E120*, String_14135E120*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_14135E120& NameDirect_14135E120(const MessageLite_14135E120& tMessage, String_14135E120&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_14135E120* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_14135E120(const String_14135E120& tLeft, const String_14135E120& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_14135E120(const MessageLite_14135E120& tLeft, const MessageLite_14135E120& tRight)
{
    return Compare_14135E120(NameOf_14135E120(tLeft, String_14135E120(NoInit_14135E120())), NameDirect_14135E120(tRight, String_14135E120(NoInit_14135E120()))) == 0;
}

struct Status_14135E120
{
    int nSystem;
    int nCode;
    Status_14135E120() {}
    Status_14135E120(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_14135E120
{
    virtual void Slot0();
    virtual void Invoke(const Status_14135E120& tStatus, const MessageLite_14135E120& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_14135E120
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_14135E120* Get() { return bOnHeap ? (Functor_14135E120*)(nTagged & ~1ull) : (Functor_14135E120*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_14135E120& tStatus, const MessageLite_14135E120& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x000000014135E120
void sub_000000014135E120(Callback_14135E120* pCallback, Status_14135E120 tStatus, const MessageLite_14135E120* pResponse)
{
    if (pCallback->IsEmpty())
        sub_000000014130A780("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_14135E120(*pResponse, Message_14135E120()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_14135E120(0, 2), Message_14135E120());
    }
}
