// iblis: std:c++17
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// The message string: data pointer, size, capacity and a 16-byte inline buffer.
struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60
__forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0()
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
        nSize = 0;
    }
    __forceinline void SetSize(unsigned long long n) { pData[n] = 0; nSize = n; }
    __forceinline explicit String_1400357E0(const char* sz) { sub_000000014005CDB0(this, sz, Length(sz)); }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            FOG_GetAllocator()->Free(pAllocation);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    __forceinline String_1400357E0& assign(const String_1400357E0& t) { return assign(t.pData, t.nSize); }
};
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern const char g_0000000141733678[];   // 0x0000000141733678
int sub_000000014144F570();   // 0x000000014144F570
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct Message_140BB7B40;
struct Message_140BB7BF0;
void sub_0000000140BB7B40(Message_140BB7B40* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7B40
void sub_0000000140BB7BF0(Message_140BB7BF0* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7BF0
struct Msg_0000000141310620;
bool sub_0000000140A04420(Msg_0000000141310620* pMessage, String_1400357E0* pText);   // 0x0000000140A04420

// The rules as they are kept between runs.
struct Message_1414822E0
{
    const void* pVtbl;                          // 0x00
    ProtoString_14132B2C0 tUnknown;             // 0x08
    unsigned int aHasBits[1];                   // 0x30
    int nCachedSize;                            // 0x34
    ProtoString_14132B2C0* pEtag;               // 0x38
    long long nTime;                            // 0x40
    ProtoString_14132B2C0* pRules;              // 0x48
    ProtoString_14132B2C0* pEndpoint;           // 0x50

    __forceinline Message_1414822E0() : pVtbl(g_0000000141733678)
    {
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        nCachedSize = 0;
        pEtag = pEmpty;
        pRules = pEmpty;
        pEndpoint = pEmpty;
        nTime = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_1414822E0();   // 0x00000001414822E0
    __forceinline void set_etag(const String_1400357E0& t)
    {
        aHasBits[0] |= 1;
        if (pEtag == g_0000000141CFBD30)
            pEtag = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        ProtoString_14132B2C0* const p = pEtag;
        if (p != reinterpret_cast<const ProtoString_14132B2C0*>(&t))
            reinterpret_cast<String_1400357E0*>(p)->assign(t);
    }
    __forceinline void set_time(long long n)
    {
        aHasBits[0] |= 2;
        nTime = n;
    }
    __forceinline void set_rules(const String_1400357E0& t) { sub_0000000140BB7B40(reinterpret_cast<Message_140BB7B40*>(this), reinterpret_cast<const ProtoString_14132B2C0*>(&t)); }
    __forceinline void set_endpoint(const String_1400357E0& t) { sub_0000000140BB7BF0(reinterpret_cast<Message_140BB7BF0*>(this), reinterpret_cast<const ProtoString_14132B2C0*>(&t)); }
};
struct IPersistence
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Save(const String_1400357E0& tKey, const String_1400357E0& tValue);
};
struct Rules_141473BE0
{
    String_1400357E0 tText;                     // 0x00
    long long nTime;                            // 0x28: in nanoseconds
    String_1400357E0 tEtag;                     // 0x30

    __forceinline Rules_141473BE0& Assign(const Rules_141473BE0& t)
    {
        tEtag.assign(t.tEtag);
        nTime = t.nTime;
        tText.assign(t.tText);
        return *this;
    }
};
struct RuleStore_141473BE0
{
    void* p00;                                  // 0x00
    String_1400357E0 tKey;                      // 0x08
    String_1400357E0 tEndpoint;                 // 0x30
    Rules_141473BE0 tKept;                      // 0x58
    IPersistence* pPersistence;                 // 0xb0

    bool sub_0000000141473BE0(const Rules_141473BE0& tRules);
};
__forceinline void Log(const char* szMessage)
{
    if (sub_000000014144F570() && sub_000000014144F570() <= 4)
        sub_0000000140B57020("Telemetry", 4, "<>", 0, szMessage);
}
// Keeps new rules, for the next run, too.
// 0x0000000141473BE0
bool RuleStore_141473BE0::sub_0000000141473BE0(const Rules_141473BE0& tRules)
{
    Message_1414822E0 tCache;
    tCache.set_etag(tRules.tEtag);
    tCache.set_time(tRules.nTime / 1000000);
    tCache.set_rules(tRules.tText);
    tCache.set_endpoint(tEndpoint);
    const String_1400357E0& tValue = String_1400357E0();
    if (!sub_0000000140A04420(reinterpret_cast<Msg_0000000141310620*>(&tCache), const_cast<String_1400357E0*>(&tValue)))
    {
        Log("FlowControl: Failed to serialize rule cache protobuf");
        return false;
    }
    if (!pPersistence->Save(tKey, String_1400357E0(tValue.pData)))
    {
        Log("FlowControl: Failed to save rule cache to persistence");
        return false;
    }
    tKept.Assign(tRules);
    return true;
}
