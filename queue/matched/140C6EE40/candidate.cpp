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

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct Text_140C6EA00
{
    const char* pData;
    unsigned long long nSize;
};

// The friend-info message the service returns.
struct FriendInfoMessage_140C6EA00
{
    char pad00[0x38];
    unsigned long long nAccountId;          // 0x38
    Text_140C6EA00* pBattleTag;             // 0x40
    Text_140C6EA00* pName;                  // 0x48
    int n50;                                // 0x50
    int n54;                                // 0x54
    int n58;                                // 0x58
    bool b5C;                               // 0x5C
    bool b5D;                               // 0x5D
    bool b5E;                               // 0x5E
    char pad5F;
    Text_140C6EA00* pNote;                  // 0x60
    unsigned char nState;                   // 0x68
};

struct FriendInfo_140C6EA00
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

struct FriendInfoRequest_140C6EA00
{
    char pad00[0x18];
    int nState;                             // 0x18
    char pad1C[0x40 - 0x1C];
    FriendInfo_140C6EA00* pResult;          // 0x40

    void OnResult(long long nError, void* p, FriendInfoMessage_140C6EA00* pMessage);
};

inline unsigned char ConvertState_140C6EA00(unsigned char nState)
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

// 0x0000000140C6EA00
__declspec(noinline) void FriendInfoRequest_140C6EA00::OnResult(long long nError, void* p, FriendInfoMessage_140C6EA00* pMessage)
{
    pResult->nError = nError;
    pResult->p18 = p;
    FriendInfo_140C6EA00* pInfo = pResult;
    if (pInfo && !nError)
    {
        pInfo->nAccountId = pMessage->nAccountId;
        ((String_140035890*)(pInfo->tBattleTag))->assign(pMessage->pBattleTag->pData, pMessage->pBattleTag->nSize);
        ((String_140035890*)(pInfo->tName))->assign(pMessage->pName->pData, pMessage->pName->nSize);
        pInfo->n88 = pMessage->n50;
        pInfo->n8C = pMessage->n54;
        pInfo->b90 = pMessage->b5C;
        pInfo->n94 = pMessage->n58;
        pInfo->b98 = pMessage->b5D;
        pInfo->nState = ConvertState_140C6EA00(pMessage->nState);
        pInfo->b9A = pMessage->b5E;
        ((String_140035890*)(pInfo->tNote))->assign(pMessage->pNote->pData, pMessage->pNote->nSize);
    }
    else
    {
        sub_0000000140BD1C10("FriendInfoRequest", 4, "<>", 0, "D2BackendServices: NetworkStateRequest: Friend Info: Could not reinterpret request result. Was TriggerInternal called?");
    }
    nState = 3;
}

struct Error_140C6EE40
{
    unsigned int nCategory;                 // 0x00
    unsigned int nCode;                     // 0x04
};

struct Handler_140C6EE40
{
    void* p00;                              // 0x00
    FriendInfoRequest_140C6EA00* pRequest;  // 0x08

    void OnResponse(const Error_140C6EE40& tError, const Message_1413F3780& tMessage);
};

// Hands the friend info the service returned to the request, or an empty one with the error.
// 0x0000000140C6EE40
void Handler_140C6EE40::OnResponse(const Error_140C6EE40& tError, const Message_1413F3780& tMessage)
{
    if (tError.nCategory == 0 && tError.nCode == 0)
        pRequest->OnResult(0, nullptr, (FriendInfoMessage_140C6EA00*)&tMessage);
    else
    {
        FriendInfoRequest_140C6EA00* pTarget = pRequest;
        Message_1413F3780 tEmpty;
        pTarget->OnResult(((unsigned long long)tError.nCategory << 32) | tError.nCode, (void*)"[INTERNAL] FriendInfo - RPC error", (FriendInfoMessage_140C6EA00*)&tEmpty);
    }
}
