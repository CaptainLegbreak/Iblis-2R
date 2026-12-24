// Hands the reply of a GetAccountState call on: the account's level info, or an empty one with the error when the call
// failed or the reply holds no account state.
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern const char g_00000001416DDE98[];   // 0x00000001416DDE98

struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Message_1410F8230
{
    void SharedDtor();   // 0x00000001410F8230
};

struct Metadata_141064820
{
    void* pInternal;                // 0x00

    Metadata_141064820() : pInternal(nullptr) {}
    ~Metadata_141064820() { sub_0000000140A02FE0(this); }
};
struct Repeated_141064820
{
    void* pArena;                   // 0x00
    unsigned long long nSizes;      // 0x08
    int nRep;                       // 0x10

    Repeated_141064820() : pArena(nullptr), nSizes(0), nRep(0) {}
    ~Repeated_141064820() { sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(this)); }
};

struct Base_141064820
{
    const void* pVtbl;

    Base_141064820() { pVtbl = g_00000001416DDE98; }
};

struct AccountLevelInfo : Base_141064820
{
    Metadata_141064820 tMetadata;           // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    Repeated_141064820 tRepeated;           // 0x18
    ProtoString_14132B2C0* pString30;       // 0x30
    void* p38;                              // 0x38
    ProtoString_14132B2C0* pString40;       // 0x40
    ProtoString_14132B2C0* pString48;       // 0x48
    void* p50;                              // 0x50
    ProtoString_14132B2C0* pString58;       // 0x58
    int n60;                                // 0x60
    bool b64;                               // 0x64
    bool b65;                               // 0x65
    bool b66;                               // 0x66
    ProtoString_14132B2C0* pString68;       // 0x68
    ProtoString_14132B2C0* pString70;       // 0x70
    void* p78;                              // 0x78

    AccountLevelInfo();
    ~AccountLevelInfo()
    {
        pVtbl = g_00000001416DDE98;
        reinterpret_cast<Message_1410F8230*>(this)->SharedDtor();
    }
};

inline AccountLevelInfo::AccountLevelInfo()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    nCachedSize = 0;
    aHasBits[0] = 0;
    pString30 = pEmpty;
    pString40 = pEmpty;
    pString48 = pEmpty;
    pString58 = pEmpty;
    pString68 = pEmpty;
    pString70 = pEmpty;
    p38 = nullptr;
    p50 = nullptr;
    b64 = false;
    b65 = false;
    n60 = 0;
    b66 = false;
    p78 = nullptr;
}

struct Message;
struct Message_141101620;
struct AccountState
{
    static Message_141101620* default_instance_;   // 0x0000000141D20710

    char unk0x00[0x18];
    AccountLevelInfo* pLevelInfo;           // 0x18
};
struct GetAccountStateResponse
{
    static Message* default_instance_;      // 0x0000000141D20C38

    char unk0x00[0x10];
    unsigned aHasBits[1];                   // 0x10
    AccountState* pState;                   // 0x18
};

inline const AccountState& GetState(const GetAccountStateResponse& t)
{
    return t.pState ? *t.pState : *reinterpret_cast<const GetAccountStateResponse*>(GetAccountStateResponse::default_instance_)->pState;
}
inline const AccountLevelInfo& GetLevelInfo(const AccountState& t)
{
    return t.pLevelInfo ? *t.pLevelInfo : *reinterpret_cast<const AccountState*>(AccountState::default_instance_)->pLevelInfo;
}

extern const int g_00000001415EAC18;   // 0x00000001415EAC18

struct Callable_141064820
{
    virtual void Slot0();
    virtual void Invoke(const int& nError, const AccountLevelInfo& tInfo);
};

// A callable kept in its own storage, or on the heap when the first word's low bit is set.
struct Callback_141064820
{
    unsigned long long nTagged;

    bool OnHeap() const { return *reinterpret_cast<const unsigned char*>(this) & 1; }
    Callable_141064820* Get()
    {
        return OnHeap() ? reinterpret_cast<Callable_141064820*>(nTagged & ~1ull) : reinterpret_cast<Callable_141064820*>(this);
    }
    void operator()(const int& nError, const AccountLevelInfo& tInfo) { Get()->Invoke(nError, tInfo); }
};

// 0x0000000141064820
void sub_0000000141064820(void* pService, const int& nError, const GetAccountStateResponse& tResponse, void* p4, void* p5, Callback_141064820& tCallback)
{
    if (nError)
    {
        tCallback(nError, AccountLevelInfo());
        return;
    }
    if (!(tResponse.aHasBits[0] & 1))
    {
        tCallback(g_00000001415EAC18, AccountLevelInfo());
        return;
    }
    tCallback(nError, GetLevelInfo(GetState(tResponse)));
}
