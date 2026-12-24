// iblis: std:c++17
struct IAllocator_14133E6A0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator_14133E6A0 { const void* pVtbl; };
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator_14133E6A0 g_DefaultAllocator;   // 0x0000000141F2E6B8
// iblis: differs the others declare it as DefaultAllocator, this function needs the members
extern IAllocator_14133E6A0* g_pAllocator;   // 0x0000000141F2E780
// iblis: differs the others declare it as IAllocator*, this function needs the members
inline IAllocator_14133E6A0* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator_14133E6A0*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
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
extern "C" int memcmp(const void* a, const void* b, unsigned long long n);
struct View_14133E6A0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    View_14133E6A0(const String_140035890& t) { nSize = t.nSize; pData = t.pData; }
};
inline int Compare_14133E6A0(const View_14133E6A0& a, const View_14133E6A0& b)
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
inline bool IsSame_14133E6A0(const String_140035890& a, const String_140035890& b) { return Compare_14133E6A0(a, b) == 0; }
struct StringIterator_14133E6A0
{
    String_140035890* const* pp;            // 0x00

    StringIterator_14133E6A0(String_140035890* const* p) : pp(p) {}
    String_140035890& operator*() const { return **pp; }
    StringIterator_14133E6A0& operator++() { ++pp; return *this; }
    bool operator!=(const StringIterator_14133E6A0& t) const { return pp != t.pp; }
};
struct Strings_14133E6A0
{
    String_140035890** ppItems;             // 0x00
    int nItems;                             // 0x08
    int nReserved;                          // 0x0C

    Strings_14133E6A0() : ppItems(nullptr), nItems(0), nReserved(0) {}
    StringIterator_14133E6A0 begin() const { return ppItems; }
    StringIterator_14133E6A0 end() const { return ppItems + nItems; }
    bool Has(const String_140035890& tText) const
    {
        for (const String_140035890& t : *this)
        {
            if (Compare_14133E6A0(t, tText) == 0)
                return true;
        }
        return false;
    }
    String_140035890* Add() { return reinterpret_cast<String_140035890*>(sub_0000000140690780(reinterpret_cast<RepeatedPtrField_140690780*>(this))); }
};
extern const char g_0000000141820868[];   // 0x0000000141820868
struct Object_141511DB0
{
    char a00[0x78];
    Strings_14133E6A0 tNames;                       // 0x78
    int n88;                                // 0x88

    Object_141511DB0();   // 0x0000000141511DB0
};
struct sub_00000001415167D0_Msg;
void sub_00000001415167D0(sub_00000001415167D0_Msg* m);   // 0x00000001415167D0
struct Message_00000001415180E0
{
    void MergeFrom(const Message_00000001415180E0& from);   // 0x00000001415180E0
};
struct Message_141516840
{
    ~Message_141516840();   // 0x0000000141516840
};
struct MessageRoot_14133E6A0
{
    const void* pVtbl;                      // 0x00
    explicit MessageRoot_14133E6A0(const void* p) : pVtbl(p) {}
};
struct MessageBase_14133E6A0 : MessageRoot_14133E6A0
{
    explicit MessageBase_14133E6A0(const void* p) : MessageRoot_14133E6A0(p) {}
    String_140035890 tUnknown;              // 0x08
};
struct Message_14133E6A0 : MessageBase_14133E6A0
{
    unsigned int aHasBits[2];               // 0x30
    char a38[0x18];                         // 0x38
    Object_141511DB0* pNames;               // 0x50
    char a58[0x50];                         // 0x58

    Message_14133E6A0(const Message_14133E6A0& t) : MessageBase_14133E6A0(g_0000000141820868)
    {
        sub_00000001415167D0(reinterpret_cast<sub_00000001415167D0_Msg*>(this));
        reinterpret_cast<Message_00000001415180E0*>(this)->MergeFrom(reinterpret_cast<const Message_00000001415180E0&>(t));
    }
    ~Message_14133E6A0() { reinterpret_cast<Message_141516840*>(this)->~Message_141516840(); }
    Object_141511DB0* MutableNames()
    {
        aHasBits[0] |= 8;
        if (!pNames)
            pNames = new (GetAllocator()->Alloc(sizeof(Object_141511DB0), 16)) Object_141511DB0();
        return pNames;
    }
};
struct Target_14133E6A0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13();
    virtual const Message_14133E6A0& Get();         // 0x70
    virtual void Set(const Message_14133E6A0& t);   // 0x78
};
struct Object_14133E6A0
{
    char a000[0x1E8];
    Target_14133E6A0* pTarget;                      // 0x1E8

    void sub_000000014133E6A0(const String_140035890& tName);
};

// 0x000000014133E6A0
void Object_14133E6A0::sub_000000014133E6A0(const String_140035890& tName)
{
    if (!pTarget || !tName.nSize)
        return;
    Message_14133E6A0 tMessage(pTarget->Get());
    Strings_14133E6A0& tNames = tMessage.MutableNames()->tNames;
    for (const String_140035890& t : tNames)
    {
        if (Compare_14133E6A0(t, tName) == 0)
            return;
    }
    *tNames.Add() = tName;
    pTarget->Set(tMessage);
}
