// iblis: std:c++17
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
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
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)
extern "C" void* __cdecl memset(void* pTo, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aInline[0x10];                         // 0x18
    static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
    __forceinline void clear()
    {
        *pData = 0;
        nSize = 0;
    }
};
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// assigns from text and length
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Version_1414606A0
{
    const void* pVtbl;                          // 0x00
    ProtoString_14132B2C0 tUnknown;             // 0x08
    unsigned int aHasBits[1];                   // 0x30
    int nCachedSize;                            // 0x34
    int nMajor;                                 // 0x38
    int nMinor;                                 // 0x3c
    ProtoString_14132B2C0* pLabel;              // 0x40
    int nPatch;                                 // 0x48

    __forceinline bool has_label() const { return (aHasBits[0] & 8) != 0; }
    __forceinline void Clear()
    {
        if (aHasBits[0] & 0xF)
        {
            memset(&nMajor, 0, 8);
            nPatch = 0;
            if (has_label())
            {
                if (pLabel != g_0000000141CFBD30)
                    pLabel->clear();
            }
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.clear();
    }
};
struct SubMessage_1414606A0;
struct Message_1414606A0;
SubMessage_1414606A0* sub_00000001414606A0(Message_1414606A0* pThis);   // 0x00000001414606A0
struct Sdk_1414607C0
{
    char a00[0x30];
    unsigned int aHasBits[1];                   // 0x30
    ProtoString_14132B2C0* pName;               // 0x38
    ProtoString_14132B2C0* pVersion;            // 0x40
    Version_1414606A0* pParsed;                 // 0x48

    __forceinline void set_name(const char* sz)
    {
        aHasBits[0] |= 1;
        if (pName == g_0000000141CFBD30)
            pName = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        ((String_1400357E0*)pName)->assign(sz, *sz ? strlen(sz) : 0);
    }

    __forceinline void set_version(const char* sz)
    {
        aHasBits[0] |= 2;
        if (pVersion == g_0000000141CFBD30)
            pVersion = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
        ((String_1400357E0*)pVersion)->assign(sz, *sz ? strlen(sz) : 0);
    }
    __forceinline const ProtoString_14132B2C0& version() const { return *pVersion; }
    __forceinline Version_1414606A0* mutable_parsed() { return reinterpret_cast<Version_1414606A0*>(sub_00000001414606A0(reinterpret_cast<Message_1414606A0*>(this))); }
    __forceinline void clear_parsed()
    {
        if (pParsed != nullptr)
            pParsed->Clear();
        aHasBits[0] &= ~4u;
    }
};
struct Message_1412B43E0;
void* sub_00000001412B43E0(Message_1412B43E0* pThis);   // 0x00000001412B43E0
struct SubMessage_1414607C0;
struct Message_1414607C0;
SubMessage_1414607C0* sub_00000001414607C0(Message_1414607C0* pThis);   // 0x00000001414607C0
bool sub_0000000141460960(const ProtoString_14132B2C0& tVersion, Version_1414606A0* pParsed);   // 0x0000000141460960
// The kit's version, at 0x0000000141730508 in the image.
static const char* const g_szVersion_141461300 = "4.0.0";

// Writes this kit's language and version into a context.
// 0x0000000141461300
void sub_0000000141461300(Message_1412B43E0* pContext)
{
    Sdk_1414607C0* const pSdk = reinterpret_cast<Sdk_1414607C0*>(sub_00000001414607C0(static_cast<Message_1414607C0*>(sub_00000001412B43E0(pContext))));
    pSdk->set_name("cpp");
    pSdk->set_version(g_szVersion_141461300);
    if (!sub_0000000141460960(pSdk->version(), pSdk->mutable_parsed()))
        pSdk->clear_parsed();
}
