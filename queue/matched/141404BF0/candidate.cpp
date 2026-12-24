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

inline const unsigned long long& Min_141404BF0(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_141404BF0 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_141404BF0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_141404BF0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_141404BF0(const String_141404BF0& tOther);
    explicit String_141404BF0(NoInit_141404BF0) {}
    ~String_141404BF0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    int Compare(const String_141404BF0& tOther) const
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
class MessageLite_141404BF0
{
public:
    MessageLite_141404BF0() {}
    ~MessageLite_141404BF0() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_141404BF0 GetTypeName() const = 0;
};
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

// The generated response message.
class Message_141404BF0 : public MessageLite_141404BF0   // vtable 0x000000014180B9F8
{
public:
    Message_141404BF0() { SharedCtor(); }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pString38 = g_0000000141DEAF58;
        bField48 = false;
        pField40 = nullptr;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_141404BF0();   // 0x000000014140B3D0
    void* Destroy(unsigned int nFlags) override;   // 0x000000014140B370
    String_141404BF0 GetTypeName() const override;   // 0x000000014140BB40

    String_141404BF0 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    ProtoString_1413B9650* pString38;       // 0x38
    void* pField40;                         // 0x40
    bool bField48;                          // 0x48
};
struct MessageVtbl_141404BF0
{
    void* pfnDestroy;
    String_141404BF0* (*pfnGetTypeName)(const MessageLite_141404BF0* pThis, String_141404BF0* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_141404BF0& NameOf_141404BF0(const MessageLite_141404BF0& tMessage, String_141404BF0&& tResult)
{
    const MessageVtbl_141404BF0* const pVtbl = *reinterpret_cast<const MessageVtbl_141404BF0* const*>(&tMessage);
    String_141404BF0* (*const pfnGetTypeName)(const MessageLite_141404BF0*, String_141404BF0*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_141404BF0& NameDirect_141404BF0(const MessageLite_141404BF0& tMessage, String_141404BF0&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_141404BF0* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_141404BF0(const String_141404BF0& tLeft, const String_141404BF0& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_141404BF0(const MessageLite_141404BF0& tLeft, const MessageLite_141404BF0& tRight)
{
    return Compare_141404BF0(NameOf_141404BF0(tLeft, String_141404BF0(NoInit_141404BF0())), NameDirect_141404BF0(tRight, String_141404BF0(NoInit_141404BF0()))) == 0;
}

struct Status_141404BF0
{
    int nSystem;
    int nCode;
    Status_141404BF0() {}
    Status_141404BF0(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_141404BF0
{
    virtual void Slot0();
    virtual void Invoke(const Status_141404BF0& tStatus, const MessageLite_141404BF0& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_141404BF0
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_141404BF0* Get() { return bOnHeap ? (Functor_141404BF0*)(nTagged & ~1ull) : (Functor_141404BF0*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_141404BF0& tStatus, const MessageLite_141404BF0& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x0000000141404BF0
void sub_0000000141404BF0(Callback_141404BF0* pCallback, Status_141404BF0 tStatus, const MessageLite_141404BF0* pResponse)
{
    if (pCallback->IsEmpty())
        sub_00000001413995E0("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_141404BF0(*pResponse, Message_141404BF0()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_141404BF0(0, 2), Message_141404BF0());
    }
}
