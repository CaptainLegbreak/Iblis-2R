// Hands the reply of a GetAccountState call on: the account's level info, or an empty one with the error when the call
// failed or the reply holds no account state.
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern const char g_00000001417CB438[];   // 0x00000001417CB438

struct ProtoString_1413B9650;
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Message_14117C750
{
    void SharedDtor();   // 0x000000014117C750
};

struct Metadata_1410E8AF0
{
    void* pInternal;                // 0x00

    Metadata_1410E8AF0() : pInternal(nullptr) {}
    ~Metadata_1410E8AF0() { sub_0000000140A7CCF0(this); }
};
struct Repeated_1410E8AF0
{
    void* pArena;                   // 0x00
    unsigned long long nSizes;      // 0x08
    int nRep;                       // 0x10

    Repeated_1410E8AF0() : pArena(nullptr), nSizes(0), nRep(0) {}
    ~Repeated_1410E8AF0() { sub_0000000140724520(reinterpret_cast<Array_140724520*>(this)); }
};

struct Base_1410E8AF0
{
    const void* pVtbl;

    Base_1410E8AF0() { pVtbl = g_00000001417CB438; }
};

struct AccountLevelInfo : Base_1410E8AF0
{
    Metadata_1410E8AF0 tMetadata;           // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    Repeated_1410E8AF0 tRepeated;           // 0x18
    ProtoString_1413B9650* pString30;       // 0x30
    void* p38;                              // 0x38
    ProtoString_1413B9650* pString40;       // 0x40
    ProtoString_1413B9650* pString48;       // 0x48
    void* p50;                              // 0x50
    ProtoString_1413B9650* pString58;       // 0x58
    int n60;                                // 0x60
    bool b64;                               // 0x64
    bool b65;                               // 0x65
    bool b66;                               // 0x66
    ProtoString_1413B9650* pString68;       // 0x68
    ProtoString_1413B9650* pString70;       // 0x70
    void* p78;                              // 0x78

    AccountLevelInfo();
    ~AccountLevelInfo()
    {
        pVtbl = g_00000001417CB438;
        reinterpret_cast<Message_14117C750*>(this)->SharedDtor();
    }
};

inline AccountLevelInfo::AccountLevelInfo()
{
    ::google::protobuf::internal::GetEmptyString();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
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
struct Message_141185B40;
struct AccountState
{
    static Message_141185B40* default_instance_;   // 0x0000000141E0F940

    char unk0x00[0x18];
    AccountLevelInfo* pLevelInfo;           // 0x18
};
struct GetAccountStateResponse
{
    static Message* default_instance_;      // 0x0000000141E0FF40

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

extern const int g_00000001416D2B34;   // 0x00000001416D2B34

struct Callable_1410E8AF0
{
    virtual void Slot0();
    virtual void Invoke(const int& nError, const AccountLevelInfo& tInfo);
};

// A callable kept in its own storage, or on the heap when the first word's low bit is set.
struct Callback_1410E8AF0
{
    unsigned long long nTagged;

    bool OnHeap() const { return *reinterpret_cast<const unsigned char*>(this) & 1; }
    Callable_1410E8AF0* Get()
    {
        return OnHeap() ? reinterpret_cast<Callable_1410E8AF0*>(nTagged & ~1ull) : reinterpret_cast<Callable_1410E8AF0*>(this);
    }
    void operator()(const int& nError, const AccountLevelInfo& tInfo) { Get()->Invoke(nError, tInfo); }
};

// 0x00000001410E8AF0
void sub_00000001410E8AF0(void* pService, const int& nError, const GetAccountStateResponse& tResponse, void* p4, void* p5, Callback_1410E8AF0& tCallback)
{
    if (nError)
    {
        tCallback(nError, AccountLevelInfo());
        return;
    }
    if (!(tResponse.aHasBits[0] & 1))
    {
        tCallback(g_00000001416D2B34, AccountLevelInfo());
        return;
    }
    tCallback(nError, GetLevelInfo(GetState(tResponse)));
}
