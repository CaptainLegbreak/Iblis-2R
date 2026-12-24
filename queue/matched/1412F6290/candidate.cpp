// iblis: std:c++17
// std::function-style invoker: takes the message, the two handles and forwards them to the captured target's
// second virtual, which receives its own copy of the message; the moved message is destroyed afterwards.

struct IAllocator_415AEB00;
struct AllocatorVtbl_1412F6290 { void* slots[4]; void (*Free)(IAllocator_415AEB00*, void*); };
struct IAllocator_415AEB00 { AllocatorVtbl_1412F6290* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_000000014005D040;
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // 0x000000014005D040
    String_000000014005D040(String_000000014005D040&& other);

    String_000000014005D040(const String_000000014005D040& other)
    {
        sub_000000014005CDB0((String_1400357E0*)this, other.pData, other.nSize);
    }

    ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            IAllocator_415AEB00* pAlloc = sub_0000000140B3AC60();
            pAlloc->pVtbl->Free(pAlloc, pOld);
        }
    }
};

struct Message_1412F6290
{
    int nKind;                          // 0x00
    String_000000014005D040 sText;      // 0x08
    int nValue;                         // 0x30
    short nExtra;                       // 0x34
};

struct ITarget_1412F6290
{
    virtual void Slot0();
    virtual void Handle(Message_1412F6290 tMessage, void* pFirst, void* pSecond);
};

struct Lambda_1412F6290
{
    ITarget_1412F6290* pTarget;

    void operator()(Message_1412F6290 tMessage, void* pFirst, void* pSecond) const
    {
        pTarget->Handle(tMessage, pFirst, pSecond);
    }
};

struct FuncImpl_1412F6290
{
    virtual void Slot0();
    Lambda_1412F6290 tFunc;             // 0x08

    void Call(Message_1412F6290&& tMessage, void*&& pFirst, void*&& pSecond);
};

// 0x00000001412F6290
void FuncImpl_1412F6290::Call(Message_1412F6290&& tMessage, void*&& pFirst, void*&& pSecond)
{
    tFunc(static_cast<Message_1412F6290&&>(tMessage), static_cast<void*&&>(pFirst), static_cast<void*&&>(pSecond));
}
