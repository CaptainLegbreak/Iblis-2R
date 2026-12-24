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

inline const unsigned long long& Min_1413E2210(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_1413E2210 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_1413E2210
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_1413E2210()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_1413E2210(const String_1413E2210& tOther);
    explicit String_1413E2210(NoInit_1413E2210) {}
    ~String_1413E2210()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    int Compare(const String_1413E2210& tOther) const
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
class MessageLite_1413E2210
{
public:
    MessageLite_1413E2210() {}
    ~MessageLite_1413E2210() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_1413E2210 GetTypeName() const = 0;
};
// google::protobuf::RepeatedPtrField
void sub_0000000140724520(struct Array_140724520* pThis);   // 0x0000000140724520
struct RepeatedField_1413E2210
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    RepeatedField_1413E2210() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
    ~RepeatedField_1413E2210() { sub_0000000140724520((struct Array_140724520*)this); }
};

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

// The generated response message.
class Message_1413E2210 : public MessageLite_1413E2210   // vtable 0x00000001418073B0
{
public:
    Message_1413E2210() { SharedCtor(); }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pString38 = g_0000000141DEAF58;
        pString40 = g_0000000141DEAF58;
        pField48 = nullptr;
        pString50 = g_0000000141DEAF58;
        pField58 = nullptr;
        nField78 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_1413E2210();   // 0x00000001413DBD90
    void* Destroy(unsigned int nFlags) override;   // 0x00000001413DBD30
    String_1413E2210 GetTypeName() const override;   // 0x00000001413DCF80

    String_1413E2210 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    ProtoString_1413B9650* pString38;        // 0x38
    ProtoString_1413B9650* pString40;        // 0x40
    void* pField48;        // 0x48
    ProtoString_1413B9650* pString50;        // 0x50
    void* pField58;        // 0x58
    RepeatedField_1413E2210 t60;           // 0x60
    int nField78;        // 0x78
};
struct MessageVtbl_1413E2210
{
    void* pfnDestroy;
    String_1413E2210* (*pfnGetTypeName)(const MessageLite_1413E2210* pThis, String_1413E2210* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_1413E2210& NameOf_1413E2210(const MessageLite_1413E2210& tMessage, String_1413E2210&& tResult)
{
    const MessageVtbl_1413E2210* const pVtbl = *reinterpret_cast<const MessageVtbl_1413E2210* const*>(&tMessage);
    String_1413E2210* (*const pfnGetTypeName)(const MessageLite_1413E2210*, String_1413E2210*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_1413E2210& NameDirect_1413E2210(const MessageLite_1413E2210& tMessage, String_1413E2210&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_1413E2210* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_1413E2210(const String_1413E2210& tLeft, const String_1413E2210& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_1413E2210(const MessageLite_1413E2210& tLeft, const MessageLite_1413E2210& tRight)
{
    return Compare_1413E2210(NameOf_1413E2210(tLeft, String_1413E2210(NoInit_1413E2210())), NameDirect_1413E2210(tRight, String_1413E2210(NoInit_1413E2210()))) == 0;
}

struct Status_1413E2210
{
    int nSystem;
    int nCode;
    Status_1413E2210() {}
    Status_1413E2210(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_1413E2210
{
    virtual void Slot0();
    virtual void Invoke(const Status_1413E2210& tStatus, const MessageLite_1413E2210& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_1413E2210
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_1413E2210* Get() { return bOnHeap ? (Functor_1413E2210*)(nTagged & ~1ull) : (Functor_1413E2210*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_1413E2210& tStatus, const MessageLite_1413E2210& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x00000001413E2210
void sub_00000001413E2210(Callback_1413E2210* pCallback, Status_1413E2210 tStatus, const MessageLite_1413E2210* pResponse)
{
    if (pCallback->IsEmpty())
        sub_00000001413995E0("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_1413E2210(*pResponse, Message_1413E2210()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_1413E2210(0, 2), Message_1413E2210());
    }
}
