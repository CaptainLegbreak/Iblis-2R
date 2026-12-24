// iblis: std:c++17
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
[[noreturn]] void sub_000000014130A780(const char* pszExpression, const char* pszFile, int nLine);   // 0x000000014130A780
// iblis: differs the assertion handler ignores its arguments, so the verified definition has none

// A string with a 16-byte inline buffer; the capacity's top bit says the storage is not owned.
struct String_141328F40
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[16];               // 0x18

    String_141328F40()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~String_141328F40()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    int Compare(const String_141328F40& other) const
    {
        unsigned long long nOther = other.nSize;
        unsigned long long nThis = nSize;
        unsigned long long nCount = nOther >= nThis ? nThis : nOther;
        if (nCount)
        {
            int nResult = memcmp(pData, other.pData, nCount);
            if (nResult)
                return nResult;
        }
        return (int)nThis - (int)nOther;
    }
};

inline bool operator==(const String_141328F40& a, const String_141328F40& b) { return a.Compare(b) == 0; }

struct IMessage_141328F40
{
    virtual void Slot0();
    virtual String_141328F40 GetTypeName() const;
};

extern const char g_0000000141718160[];   // 0x0000000141718160

// The generated message (0x40 bytes) that stands for "no response".
struct Message_141328F40
{
    const void* pVtbl;              // 0x00
    String_141328F40 tUnknown;      // 0x08
    union
    {
        struct { unsigned int aHasBits[1]; int nCachedSize; };   // 0x30
        unsigned long long nState;                              // 0x30
    };
    void* n38;                      // 0x38

    Message_141328F40() : pVtbl(g_0000000141718160)
    {
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n38 = 0;
    }
    ~Message_141328F40()
    {
        pVtbl = g_0000000141718160;
    }
    IMessage_141328F40& Base() { return *(IMessage_141328F40*)this; }
};

struct Status_141328F40
{
    int nCategory;
    int nCode;
    Status_141328F40(int a, int b) : nCategory(a), nCode(b) {}
};

struct ICallable_141328F40
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const Status_141328F40& tStatus, const IMessage_141328F40& tMessage);
};

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Callback_141328F40
{
    union { unsigned char bHeap : 1; unsigned long long nValue; };

    ICallable_141328F40* Get()
    {
        return bHeap ? (ICallable_141328F40*)(nValue & ~1ull) : (ICallable_141328F40*)this;
    }
    void operator()(const Status_141328F40& tStatus, const IMessage_141328F40& tMessage) { Get()->Invoke(tStatus, tMessage); }
    // The same test through a signed byte: with one spelling the compiler moves the load above the branch.
    ICallable_141328F40* GetSigned() { return (*(signed char*)&nValue & 1) ? (ICallable_141328F40*)(nValue & ~1ull) : (ICallable_141328F40*)this; }
    void Fail(const Status_141328F40& tStatus, const IMessage_141328F40& tMessage) { GetSigned()->Invoke(tStatus, tMessage); }
    bool IsSet() { return Get() != 0; }
};

// The names, compared as the original does (the empty message's name is asked first).
inline bool SameType(const IMessage_141328F40& a, const IMessage_141328F40& b) { return a.GetTypeName() == b.GetTypeName(); }

// Hands a call's result to the callback. A message of the wrong type becomes status 2 with an empty message.
// 0x0000000141328F40
void sub_0000000141328F40(Callback_141328F40& callback, Status_141328F40 tStatus, const IMessage_141328F40& tMessage)
{
    if (!callback.IsSet())
        sub_000000014130A780("ASSERT(callback)", "D:\\jenkins\\workspace\\diablo2_pipeline\\src\\lib\\Rpc\\include\\Rpc\\Transport.h", 0x114);
    if (SameType(tMessage, Message_141328F40().Base()))
        callback(tStatus, tMessage);
    else
        callback.Fail(Status_141328F40(0, 2), Message_141328F40().Base());
}
