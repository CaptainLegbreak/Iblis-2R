// iblis: std:c++17
struct IAllocator_1412B7770
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator_1412B7770 { const void* pVtbl; };
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator_1412B7770 g_DefaultAllocator;   // 0x0000000141E3F448
// iblis: differs the others declare it as DefaultAllocator, this function needs the members
extern IAllocator_1412B7770* g_pAllocator;   // 0x0000000141E3F510
// iblis: differs the others declare it as IAllocator*, this function needs the members
inline IAllocator_1412B7770* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator_1412B7770*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern "C" void* memset(void* p, int n, unsigned long long nSize);
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0& operator=(const String_1400357E0& t)
    {
        if (this != &t)
            assign(t.pData, t.nSize);
        return *this;
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct ProtoString_14132B2C0;
const ProtoString_14132B2C0* GetEmptyString();   // 0x00000001406A3620
// iblis: differs the others declare it as string const&(), this function needs the members
extern String_1400357E0* g_0000000141CFBD30;   // 0x0000000141CFBD30
// iblis: differs the others declare it as ProtoString_14132B2C0*, this function needs the members
struct RepeatedPtrField_140620C60;
ProtoString_14132B2C0* sub_0000000140620C60(RepeatedPtrField_140620C60* pField);   // 0x0000000140620C60
inline void* operator new(unsigned long long, void* p) noexcept { return p; }
struct Strings_1412B7770
{
    String_1400357E0** ppItems;             // 0x00
    int nItems;                             // 0x08
    int nReserved;                          // 0x0C
    int nTotal;                             // 0x10

    Strings_1412B7770() : ppItems(nullptr), nItems(0), nReserved(0), nTotal(0) {}
    String_1400357E0* Add() { return reinterpret_cast<String_1400357E0*>(sub_0000000140620C60(reinterpret_cast<RepeatedPtrField_140620C60*>(this))); }
};
struct Message_140BB7A90;
void sub_0000000140BB7A90(Message_140BB7A90* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7A90
struct Message_14139A1C0;
void sub_000000014139A1C0(Message_14139A1C0* pMessage);   // 0x000000014139A1C0
extern const char g_00000001417240F8[];   // 0x00000001417240F8
inline String_1400357E0* Make_1412B7770()
{
    void* p = GetAllocator()->Alloc(sizeof(String_1400357E0), 16);
    if (!p)
        return nullptr;
    return new (p) String_1400357E0();
}
struct MessageRoot_1412B7770
{
    const void* pVtbl;                      // 0x00
    explicit MessageRoot_1412B7770(const void* p) : pVtbl(p) {}
};
struct MessageBase_1412B7770 : MessageRoot_1412B7770
{
    explicit MessageBase_1412B7770(const void* p) : MessageRoot_1412B7770(p) {}
    String_1400357E0 tUnknown;              // 0x08
};
struct Message_1412B7770 : MessageBase_1412B7770
{
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    String_1400357E0* pName;                // 0x38
    String_1400357E0* pValue;               // 0x40
    Strings_1412B7770 tNames;                       // 0x48

    Message_1412B7770() : MessageBase_1412B7770(g_00000001417240F8)
    {
        GetEmptyString();
        nCachedSize = 0;
        String_1400357E0* pEmpty = g_0000000141CFBD30;
        pName = pEmpty;
        pValue = pEmpty;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_1412B7770() { sub_000000014139A1C0(reinterpret_cast<Message_14139A1C0*>(this)); }
    String_1400357E0* MutableName()
    {
        aHasBits[0] |= 1;
        if (pName == g_0000000141CFBD30)
            pName = Make_1412B7770();
        return pName;
    }
};
struct Flags_1412B7770
{
    char a000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char a0AC[0x179 - 0xAC];
    bool bEnabled;                          // 0x179

    bool Has() const { return nFlags >> 4 & 1; }
};
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();
struct Owner_1412B8AD0
{
    char a000[0xE8];
    Flags_1412B7770* pFlags;                        // 0x0E8
    char a0F0[0x1E8 - 0xF0];
    void* pTarget;                          // 0x1E8
    char a1F0[0x220 - 0x1F0];
    String_1400357E0* pNames;               // 0x220
    unsigned long long nNames;              // 0x228

    bool sub_00000001412B8AD0(void* pArg, int nValue);   // 0x00000001412B8AD0
    void sub_00000001412B7770(const String_1400357E0& tName, const String_1400357E0& tValue);
};

// 0x00000001412B7770
void Owner_1412B8AD0::sub_00000001412B7770(const String_1400357E0& tName, const String_1400357E0& tValue)
{
    if (pFlags && pFlags->Has() && g_0000000141DCE268)
        GetCurrentThreadId();
    if (!pFlags->bEnabled || !pTarget)
        return;
    Message_1412B7770 tMessage;
    *tMessage.MutableName() = tName;
    sub_0000000140BB7A90(reinterpret_cast<Message_140BB7A90*>(&tMessage), reinterpret_cast<const ProtoString_14132B2C0*>(&tValue));
    for (const String_1400357E0* p = pNames, *pEnd = pNames + nNames; p != pEnd; ++p)
        *tMessage.tNames.Add() = *p;
    sub_00000001412B8AD0(&tMessage, 6);
}
