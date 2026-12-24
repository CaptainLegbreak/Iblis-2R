// iblis: std:c++17
struct IAllocator_1412B7BE0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator_1412B7BE0 { const void* pVtbl; };
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator_1412B7BE0 g_DefaultAllocator;   // 0x0000000141E3F448
// iblis: differs the others declare it as DefaultAllocator, this function needs the members
extern IAllocator_1412B7BE0* g_pAllocator;   // 0x0000000141E3F510
// iblis: differs the others declare it as IAllocator*, this function needs the members
inline IAllocator_1412B7BE0* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator_1412B7BE0*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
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
extern "C" int memcmp(const void* a, const void* b, unsigned long long n);
struct View_1412B7BE0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    View_1412B7BE0(const String_1400357E0& t) { nSize = t.nSize; pData = t.pData; }
};
inline int Compare_1412B7BE0(const View_1412B7BE0& a, const View_1412B7BE0& b)
{
    const unsigned long long nRight = b.nSize;
    const unsigned long long nLeft = a.nSize;
    const unsigned long long nCount = nRight < nLeft ? nRight : nLeft;
    if (nCount)
    {
        const int nResult = memcmp(a.pData, b.pData, nCount);
        if (nResult)
            return nResult;
    }
    return (int)nLeft - (int)nRight;
}
inline bool IsSame_1412B7BE0(const String_1400357E0& a, const String_1400357E0& b) { return Compare_1412B7BE0(a, b) == 0; }
struct StringIterator_1412B7BE0
{
    String_1400357E0* const* pp;            // 0x00

    StringIterator_1412B7BE0(String_1400357E0* const* p) : pp(p) {}
    String_1400357E0& operator*() const { return **pp; }
    StringIterator_1412B7BE0& operator++() { ++pp; return *this; }
    bool operator!=(const StringIterator_1412B7BE0& t) const { return pp != t.pp; }
};
struct Strings_1412B7BE0
{
    String_1400357E0** ppItems;             // 0x00
    int nItems;                             // 0x08
    int nReserved;                          // 0x0C

    Strings_1412B7BE0() : ppItems(nullptr), nItems(0), nReserved(0) {}
    StringIterator_1412B7BE0 begin() const { return ppItems; }
    StringIterator_1412B7BE0 end() const { return ppItems + nItems; }
    bool Has(const String_1400357E0& tText) const
    {
        for (const String_1400357E0& t : *this)
        {
            if (Compare_1412B7BE0(t, tText) == 0)
                return true;
        }
        return false;
    }
    String_1400357E0* Add() { return reinterpret_cast<String_1400357E0*>(sub_0000000140620C60(reinterpret_cast<RepeatedPtrField_140620C60*>(this))); }
};
extern const char g_00000001417339E8[];   // 0x00000001417339E8
struct Object_141483770
{
    char a00[0x78];
    Strings_1412B7BE0 tNames;                       // 0x78
    int n88;                                // 0x88

    Object_141483770();   // 0x0000000141483770
};
struct sub_0000000141488190_Msg;
void sub_0000000141488190(sub_0000000141488190_Msg* m);   // 0x0000000141488190
struct Message_0000000141489AA0
{
    void MergeFrom(const Message_0000000141489AA0& from);   // 0x0000000141489AA0
};
struct Message_141488200
{
    ~Message_141488200();   // 0x0000000141488200
};
struct MessageRoot_1412B7BE0
{
    const void* pVtbl;                      // 0x00
    explicit MessageRoot_1412B7BE0(const void* p) : pVtbl(p) {}
};
struct MessageBase_1412B7BE0 : MessageRoot_1412B7BE0
{
    explicit MessageBase_1412B7BE0(const void* p) : MessageRoot_1412B7BE0(p) {}
    String_1400357E0 tUnknown;              // 0x08
};
struct Message_1412B7BE0 : MessageBase_1412B7BE0
{
    unsigned int aHasBits[2];               // 0x30
    char a38[0x18];                         // 0x38
    Object_141483770* pNames;               // 0x50
    char a58[0x50];                         // 0x58

    Message_1412B7BE0(const Message_1412B7BE0& t) : MessageBase_1412B7BE0(g_00000001417339E8)
    {
        sub_0000000141488190(reinterpret_cast<sub_0000000141488190_Msg*>(this));
        reinterpret_cast<Message_0000000141489AA0*>(this)->MergeFrom(reinterpret_cast<const Message_0000000141489AA0&>(t));
    }
    ~Message_1412B7BE0() { reinterpret_cast<Message_141488200*>(this)->~Message_141488200(); }
    Object_141483770* MutableNames()
    {
        aHasBits[0] |= 8;
        if (!pNames)
            pNames = new (GetAllocator()->Alloc(sizeof(Object_141483770), 16)) Object_141483770();
        return pNames;
    }
};
struct Target_1412B7BE0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13();
    virtual const Message_1412B7BE0& Get();         // 0x70
    virtual void Set(const Message_1412B7BE0& t);   // 0x78
};
struct Object_1412B7BE0
{
    char a000[0x1E8];
    Target_1412B7BE0* pTarget;                      // 0x1E8

    void sub_00000001412B7BE0(const String_1400357E0& tName);
};

// 0x00000001412B7BE0
void Object_1412B7BE0::sub_00000001412B7BE0(const String_1400357E0& tName)
{
    if (!pTarget || !tName.nSize)
        return;
    Message_1412B7BE0 tMessage(pTarget->Get());
    Strings_1412B7BE0& tNames = tMessage.MutableNames()->tNames;
    for (const String_1400357E0& t : tNames)
    {
        if (Compare_1412B7BE0(t, tName) == 0)
            return;
    }
    *tNames.Add() = tName;
    pTarget->Set(tMessage);
}
