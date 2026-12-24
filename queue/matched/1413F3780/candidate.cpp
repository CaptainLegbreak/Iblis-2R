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

inline const unsigned long long& Min_1413F3780(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_1413F3780 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_1413F3780
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_1413F3780()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_1413F3780(const String_1413F3780& tOther);
    explicit String_1413F3780(NoInit_1413F3780) {}
    ~String_1413F3780()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    int Compare(const String_1413F3780& tOther) const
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
class MessageLite_1413F3780
{
public:
    MessageLite_1413F3780() {}
    ~MessageLite_1413F3780() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_1413F3780 GetTypeName() const = 0;
};
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

// The generated response message.
class Message_1413F3780 : public MessageLite_1413F3780   // vtable 0x0000000141809628
{
public:
    Message_1413F3780() { SharedCtor(); }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pField38 = nullptr;
        pString40 = g_0000000141DEAF58;
        pString48 = g_0000000141DEAF58;
        pField50 = nullptr;
        bField5C = false;
        bField5D = false;
        nField58 = 0;
        pString60 = g_0000000141DEAF58;
        nField68 = 0;
        bField5E = false;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_1413F3780();   // 0x00000001413F22F0
    void* Destroy(unsigned int nFlags) override;   // 0x00000001413F2290
    String_1413F3780 GetTypeName() const override;   // 0x00000001413F3380

    String_1413F3780 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    void* pField38;        // 0x38
    ProtoString_1413B9650* pString40;        // 0x40
    ProtoString_1413B9650* pString48;        // 0x48
    void* pField50;        // 0x50
    int nField58;        // 0x58
    bool bField5C;        // 0x5C
    bool bField5D;        // 0x5D
    bool bField5E;        // 0x5E
    char unk0x5F[1];
    ProtoString_1413B9650* pString60;        // 0x60
    int nField68;        // 0x68
};
struct MessageVtbl_1413F3780
{
    void* pfnDestroy;
    String_1413F3780* (*pfnGetTypeName)(const MessageLite_1413F3780* pThis, String_1413F3780* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_1413F3780& NameOf_1413F3780(const MessageLite_1413F3780& tMessage, String_1413F3780&& tResult)
{
    const MessageVtbl_1413F3780* const pVtbl = *reinterpret_cast<const MessageVtbl_1413F3780* const*>(&tMessage);
    String_1413F3780* (*const pfnGetTypeName)(const MessageLite_1413F3780*, String_1413F3780*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_1413F3780& NameDirect_1413F3780(const MessageLite_1413F3780& tMessage, String_1413F3780&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_1413F3780* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_1413F3780(const String_1413F3780& tLeft, const String_1413F3780& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_1413F3780(const MessageLite_1413F3780& tLeft, const MessageLite_1413F3780& tRight)
{
    return Compare_1413F3780(NameOf_1413F3780(tLeft, String_1413F3780(NoInit_1413F3780())), NameDirect_1413F3780(tRight, String_1413F3780(NoInit_1413F3780()))) == 0;
}

struct Status_1413F3780
{
    int nSystem;
    int nCode;
    Status_1413F3780() {}
    Status_1413F3780(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_1413F3780
{
    virtual void Slot0();
    virtual void Invoke(const Status_1413F3780& tStatus, const MessageLite_1413F3780& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_1413F3780
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_1413F3780* Get() { return bOnHeap ? (Functor_1413F3780*)(nTagged & ~1ull) : (Functor_1413F3780*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_1413F3780& tStatus, const MessageLite_1413F3780& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x00000001413F3780
void sub_00000001413F3780(Callback_1413F3780* pCallback, Status_1413F3780 tStatus, const MessageLite_1413F3780* pResponse)
{
    if (pCallback->IsEmpty())
        sub_00000001413995E0("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_1413F3780(*pResponse, Message_1413F3780()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_1413F3780(0, 2), Message_1413F3780());
    }
}
