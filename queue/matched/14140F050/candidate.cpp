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

inline const unsigned long long& Min_14140F050(const unsigned long long& a, const unsigned long long& b) { return b < a ? b : a; }
struct NoInit_14140F050 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_14140F050
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_14140F050()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_14140F050(const String_14140F050& tOther);
    explicit String_14140F050(NoInit_14140F050) {}
    ~String_14140F050()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    int Compare(const String_14140F050& tOther) const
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
class MessageLite_14140F050
{
public:
    MessageLite_14140F050() {}
    ~MessageLite_14140F050() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_14140F050 GetTypeName() const = 0;
};
// google::protobuf::RepeatedPtrField
void sub_0000000140724520(struct Array_140724520* pThis);   // 0x0000000140724520
struct RepeatedField_14140F050
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    RepeatedField_14140F050() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
    ~RepeatedField_14140F050() { sub_0000000140724520((struct Array_140724520*)this); }
};

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

// The generated response message.
class Message_14140F050 : public MessageLite_14140F050   // vtable 0x000000014180C370
{
public:
    Message_14140F050() { SharedCtor(); }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pString38 = g_0000000141DEAF58;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_14140F050();   // 0x0000000141411CB0
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141411BD0
    String_14140F050 GetTypeName() const override;   // 0x00000001414125D0

    String_14140F050 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    ProtoString_1413B9650* pString38;        // 0x38
    RepeatedField_14140F050 t40;           // 0x40
};
struct MessageVtbl_14140F050
{
    void* pfnDestroy;
    String_14140F050* (*pfnGetTypeName)(const MessageLite_14140F050* pThis, String_14140F050* pResult);
};
// GetTypeName() with the slot loaded into a register first, as the original does.
inline const String_14140F050& NameOf_14140F050(const MessageLite_14140F050& tMessage, String_14140F050&& tResult)
{
    const MessageVtbl_14140F050* const pVtbl = *reinterpret_cast<const MessageVtbl_14140F050* const*>(&tMessage);
    String_14140F050* (*const pfnGetTypeName)(const MessageLite_14140F050*, String_14140F050*) = pVtbl->pfnGetTypeName;
    return *pfnGetTypeName(&tMessage, &tResult);
}
inline const String_14140F050& NameDirect_14140F050(const MessageLite_14140F050& tMessage, String_14140F050&& tResult)
{
    return *(*reinterpret_cast<const MessageVtbl_14140F050* const*>(&tMessage))->pfnGetTypeName(&tMessage, &tResult);
}
inline int Compare_14140F050(const String_14140F050& tLeft, const String_14140F050& tRight) { return tLeft.Compare(tRight); }
inline bool IsSameType_14140F050(const MessageLite_14140F050& tLeft, const MessageLite_14140F050& tRight)
{
    return Compare_14140F050(NameOf_14140F050(tLeft, String_14140F050(NoInit_14140F050())), NameDirect_14140F050(tRight, String_14140F050(NoInit_14140F050()))) == 0;
}

struct Status_14140F050
{
    int nSystem;
    int nCode;
    Status_14140F050() {}
    Status_14140F050(int nS, int nC) : nSystem(nS), nCode(nC) {}
};

struct Functor_14140F050
{
    virtual void Slot0();
    virtual void Invoke(const Status_14140F050& tStatus, const MessageLite_14140F050& tResponse);
};
// A function object: held in place, or a tagged pointer to one on the heap.
struct Callback_14140F050
{
    union
    {
        unsigned long long nTagged;        // 0x00, bit 0: the function object is on the heap
        unsigned char bOnHeap : 1;
    };

    Functor_14140F050* Get() { return bOnHeap ? (Functor_14140F050*)(nTagged & ~1ull) : (Functor_14140F050*)this; }
    bool IsEmpty() { return Get() == nullptr; }
    void operator()(const Status_14140F050& tStatus, const MessageLite_14140F050& tResponse) { Get()->Invoke(tStatus, tResponse); }
};

// Hands a response to the caller's callback; a response of the wrong type becomes an error with an empty message.
// 0x000000014140F050
void sub_000000014140F050(Callback_14140F050* pCallback, Status_14140F050 tStatus, const MessageLite_14140F050* pResponse)
{
    if (pCallback->IsEmpty())
        sub_00000001413995E0("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (IsSameType_14140F050(*pResponse, Message_14140F050()))
        (*pCallback)(tStatus, *pResponse);
    else
    {
        _ReadWriteBarrier();   // keeps the heap-bit test in this branch, where the original has it
        (*pCallback)(Status_14140F050(0, 2), Message_14140F050());
    }
}
