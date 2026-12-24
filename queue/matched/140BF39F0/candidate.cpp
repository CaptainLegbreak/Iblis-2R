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

struct NoInit_141364940 {};
// blz::string: 24 bytes of header, then a 16-byte inline buffer.
struct String_141364940
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18

    String_141364940()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
    String_141364940(const String_141364940& tOther);
    explicit String_141364940(NoInit_141364940) {}
    ~String_141364940()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    int Compare(const String_141364940& tOther) const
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
class MessageLite_141364940
{
public:
    MessageLite_141364940() {}
    ~MessageLite_141364940() {}
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual String_141364940 GetTypeName() const = 0;
};
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// The generated response message.
class Message_141364940 : public MessageLite_141364940   // vtable 0x000000014171C738
{
public:
    Message_141364940() { SharedCtor(); }
    void SharedCtor()
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pField38 = nullptr;
        pString40 = g_0000000141CFBD30;
        pString48 = g_0000000141CFBD30;
        pField50 = nullptr;
        bField5C = false;
        bField5D = false;
        nField58 = 0;
        pString60 = g_0000000141CFBD30;
        nField68 = 0;
        bField5E = false;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_141364940();   // 0x00000001413634B0
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141363450
    String_141364940 GetTypeName() const override;   // 0x0000000141364540

    String_141364940 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];              // 0x30
    int nCachedSize;                       // 0x34
    void* pField38;        // 0x38
    ProtoString_14132B2C0* pString40;        // 0x40
    ProtoString_14132B2C0* pString48;        // 0x48
    void* pField50;        // 0x50
    int nField58;        // 0x58
    bool bField5C;        // 0x5C
    bool bField5D;        // 0x5D
    bool bField5E;        // 0x5E
    char unk0x5F[1];
    ProtoString_14132B2C0* pString60;        // 0x60
    int nField68;        // 0x68
};

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Text_140BF35B0
{
    const char* pData;
    unsigned long long nSize;
};

// The friend-info message the service returns.
struct FriendInfoMessage_140BF35B0
{
    char pad00[0x38];
    unsigned long long nAccountId;          // 0x38
    Text_140BF35B0* pBattleTag;             // 0x40
    Text_140BF35B0* pName;                  // 0x48
    int n50;                                // 0x50
    int n54;                                // 0x54
    int n58;                                // 0x58
    bool b5C;                               // 0x5C
    bool b5D;                               // 0x5D
    bool b5E;                               // 0x5E
    char pad5F;
    Text_140BF35B0* pNote;                  // 0x60
    unsigned char nState;                   // 0x68
};

struct FriendInfo_140BF35B0
{
    char pad00[0x10];
    long long nError;                       // 0x10
    void* p18;                              // 0x18
    char pad20[0x30 - 0x20];
    unsigned long long nAccountId;          // 0x30
    char tBattleTag[0x28];                  // 0x38
    char tName[0x28];                       // 0x60
    int n88;                                // 0x88
    int n8C;                                // 0x8C
    bool b90;                               // 0x90
    char pad91[3];
    int n94;                                // 0x94
    bool b98;                               // 0x98
    unsigned char nState;                   // 0x99
    bool b9A;                               // 0x9A
    char pad9B[5];
    char tNote[0x28];                       // 0xA0
};

struct FriendInfoRequest_140BF35B0
{
    char pad00[0x18];
    int nState;                             // 0x18
    char pad1C[0x40 - 0x1C];
    FriendInfo_140BF35B0* pResult;          // 0x40

    void OnResult(long long nError, void* p, FriendInfoMessage_140BF35B0* pMessage);
};

inline unsigned char ConvertState_140BF35B0(unsigned char nState)
{
    switch (nState)
    {
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    }
    return 0;
}

// 0x0000000140BF35B0
__declspec(noinline) void FriendInfoRequest_140BF35B0::OnResult(long long nError, void* p, FriendInfoMessage_140BF35B0* pMessage)
{
    pResult->nError = nError;
    pResult->p18 = p;
    FriendInfo_140BF35B0* pInfo = pResult;
    if (pInfo && !nError)
    {
        pInfo->nAccountId = pMessage->nAccountId;
        ((String_1400357E0*)(pInfo->tBattleTag))->assign(pMessage->pBattleTag->pData, pMessage->pBattleTag->nSize);
        ((String_1400357E0*)(pInfo->tName))->assign(pMessage->pName->pData, pMessage->pName->nSize);
        pInfo->n88 = pMessage->n50;
        pInfo->n8C = pMessage->n54;
        pInfo->b90 = pMessage->b5C;
        pInfo->n94 = pMessage->n58;
        pInfo->b98 = pMessage->b5D;
        pInfo->nState = ConvertState_140BF35B0(pMessage->nState);
        pInfo->b9A = pMessage->b5E;
        ((String_1400357E0*)(pInfo->tNote))->assign(pMessage->pNote->pData, pMessage->pNote->nSize);
    }
    else
    {
        sub_0000000140B57020("FriendInfoRequest", 4, "<>", 0, "D2BackendServices: NetworkStateRequest: Friend Info: Could not reinterpret request result. Was TriggerInternal called?");
    }
    nState = 3;
}

struct Error_140BF39F0
{
    unsigned int nCategory;                 // 0x00
    unsigned int nCode;                     // 0x04
};

struct Handler_140BF39F0
{
    void* p00;                              // 0x00
    FriendInfoRequest_140BF35B0* pRequest;  // 0x08

    void OnResponse(const Error_140BF39F0& tError, const Message_141364940& tMessage);
};

// Hands the friend info the service returned to the request, or an empty one with the error.
// 0x0000000140BF39F0
void Handler_140BF39F0::OnResponse(const Error_140BF39F0& tError, const Message_141364940& tMessage)
{
    if (tError.nCategory == 0 && tError.nCode == 0)
        pRequest->OnResult(0, nullptr, (FriendInfoMessage_140BF35B0*)&tMessage);
    else
    {
        FriendInfoRequest_140BF35B0* pTarget = pRequest;
        Message_141364940 tEmpty;
        pTarget->OnResult(((unsigned long long)tError.nCategory << 32) | tError.nCode, (void*)"[INTERNAL] FriendInfo - RPC error", (FriendInfoMessage_140BF35B0*)&tEmpty);
    }
}
