// iblis: std:c++17
struct IAllocator_14133E230
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator_14133E230 { const void* pVtbl; };
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator_14133E230 g_DefaultAllocator;   // 0x0000000141F2E6B8
// iblis: differs the others declare it as DefaultAllocator, this function needs the members
extern IAllocator_14133E230* g_pAllocator;   // 0x0000000141F2E780
// iblis: differs the others declare it as IAllocator*, this function needs the members
inline IAllocator_14133E230* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator_14133E230*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern "C" void* memset(void* p, int n, unsigned long long nSize);
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890& operator=(const String_140035890& t)
    {
        if (this != &t)
            assign(t.pData, t.nSize);
        return *this;
    }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
struct ProtoString_1413B9650;
const ProtoString_1413B9650* GetEmptyString();   // 0x0000000140713320
// iblis: differs the others declare it as string const&(), this function needs the members
extern String_140035890* g_0000000141DEAF58;   // 0x0000000141DEAF58
// iblis: differs the others declare it as ProtoString_1413B9650*, this function needs the members
struct RepeatedPtrField_140690780;
ProtoString_1413B9650* sub_0000000140690780(RepeatedPtrField_140690780* pField);   // 0x0000000140690780
inline void* operator new(unsigned long long, void* p) noexcept { return p; }
struct Strings_14133E230
{
    String_140035890** ppItems;             // 0x00
    int nItems;                             // 0x08
    int nReserved;                          // 0x0C
    int nTotal;                             // 0x10

    Strings_14133E230() : ppItems(nullptr), nItems(0), nReserved(0), nTotal(0) {}
    String_140035890* Add() { return reinterpret_cast<String_140035890*>(sub_0000000140690780(reinterpret_cast<RepeatedPtrField_140690780*>(this))); }
};
struct Message_140C32A00;
void sub_0000000140C32A00(Message_140C32A00* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32A00
struct Message_141428FF0;
void sub_0000000141428FF0(Message_141428FF0* pMessage);   // 0x0000000141428FF0
extern const char g_0000000141810FB8[];   // 0x0000000141810FB8
inline String_140035890* Make_14133E230()
{
    void* p = GetAllocator()->Alloc(sizeof(String_140035890), 16);
    if (!p)
        return nullptr;
    return new (p) String_140035890();
}
struct MessageRoot_14133E230
{
    const void* pVtbl;                      // 0x00
    explicit MessageRoot_14133E230(const void* p) : pVtbl(p) {}
};
struct MessageBase_14133E230 : MessageRoot_14133E230
{
    explicit MessageBase_14133E230(const void* p) : MessageRoot_14133E230(p) {}
    String_140035890 tUnknown;              // 0x08
};
struct Message_14133E230 : MessageBase_14133E230
{
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    String_140035890* pName;                // 0x38
    String_140035890* pValue;               // 0x40
    Strings_14133E230 tNames;                       // 0x48

    Message_14133E230() : MessageBase_14133E230(g_0000000141810FB8)
    {
        GetEmptyString();
        nCachedSize = 0;
        String_140035890* pEmpty = g_0000000141DEAF58;
        pName = pEmpty;
        pValue = pEmpty;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Message_14133E230() { sub_0000000141428FF0(reinterpret_cast<Message_141428FF0*>(this)); }
    String_140035890* MutableName()
    {
        aHasBits[0] |= 1;
        if (pName == g_0000000141DEAF58)
            pName = Make_14133E230();
        return pName;
    }
};
struct Flags_14133E230
{
    char a000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char a0AC[0x179 - 0xAC];
    bool bEnabled;                          // 0x179

    bool Has() const { return nFlags >> 4 & 1; }
};
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();
struct Owner_14133F590
{
    char a000[0xE8];
    Flags_14133E230* pFlags;                        // 0x0E8
    char a0F0[0x1E8 - 0xF0];
    void* pTarget;                          // 0x1E8
    char a1F0[0x220 - 0x1F0];
    String_140035890* pNames;               // 0x220
    unsigned long long nNames;              // 0x228

    bool sub_000000014133F590(void* pArg, int nValue);   // 0x000000014133F590
    void sub_000000014133E230(const String_140035890& tName, const String_140035890& tValue);
};

// 0x000000014133E230
void Owner_14133F590::sub_000000014133E230(const String_140035890& tName, const String_140035890& tValue)
{
    if (pFlags && pFlags->Has() && g_0000000141EBD620)
        GetCurrentThreadId();
    if (!pFlags->bEnabled || !pTarget)
        return;
    Message_14133E230 tMessage;
    *tMessage.MutableName() = tName;
    sub_0000000140C32A00(reinterpret_cast<Message_140C32A00*>(&tMessage), reinterpret_cast<const ProtoString_1413B9650*>(&tValue));
    for (const String_140035890* p = pNames, *pEnd = pNames + nNames; p != pEnd; ++p)
        *tMessage.tNames.Add() = *p;
    sub_000000014133F590(&tMessage, 6);
}
