// iblis: std:c++17
// std::function-style invoker: takes the message, the two handles and forwards them to the captured target's
// second virtual, which receives its own copy of the message; the moved message is destroyed afterwards.

struct IAllocator_415AEB00;
struct AllocatorVtbl_141384A80 { void* slots[4]; void (*Free)(IAllocator_415AEB00*, void*); };
struct IAllocator_415AEB00 { AllocatorVtbl_141384A80* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_000000014005D060;
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // 0x000000014005D060
    String_000000014005D060(String_000000014005D060&& other);

    String_000000014005D060(const String_000000014005D060& other)
    {
        sub_000000014005CDA0((String_140035890*)this, other.pData, other.nSize);
    }

    ~String_000000014005D060()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            IAllocator_415AEB00* pAlloc = sub_0000000140BB4BD0();
            pAlloc->pVtbl->Free(pAlloc, pOld);
        }
    }
};

struct Message_141384A80
{
    int nKind;                          // 0x00
    String_000000014005D060 sText;      // 0x08
    int nValue;                         // 0x30
    short nExtra;                       // 0x34
};

struct ITarget_141384A80
{
    virtual void Slot0();
    virtual void Handle(Message_141384A80 tMessage, void* pFirst, void* pSecond);
};

struct Lambda_141384A80
{
    ITarget_141384A80* pTarget;

    void operator()(Message_141384A80 tMessage, void* pFirst, void* pSecond) const
    {
        pTarget->Handle(tMessage, pFirst, pSecond);
    }
};

struct FuncImpl_141384A80
{
    virtual void Slot0();
    Lambda_141384A80 tFunc;             // 0x08

    void Call(Message_141384A80&& tMessage, void*&& pFirst, void*&& pSecond);
};

// 0x0000000141384A80
void FuncImpl_141384A80::Call(Message_141384A80&& tMessage, void*&& pFirst, void*&& pSecond)
{
    tFunc(static_cast<Message_141384A80&&>(tMessage), static_cast<void*&&>(pFirst), static_cast<void*&&>(pSecond));
}
