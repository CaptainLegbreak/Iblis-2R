extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A counted string: the text follows the header, or is outside when the length's top bit is set.
struct SharedText_1409420D0
{
    virtual void Destroy(int nFlags);           // 0x00
    long volatile nRefs;                        // 0x08
    int nLength;                                // 0x10
    int n14;                                    // 0x14
    long long n18;                              // 0x18
    union
    {
        char aText[1];                          // 0x20
        const char* pText;                      // 0x20
    };

    const char* c_str() const { return nLength < 0 ? pText : aText; }
};

// A counted reference to a shared string.
struct TextRef_1409420D0
{
    SharedText_1409420D0* pShared;              // 0x00

    __forceinline static void Delete(SharedText_1409420D0* pMemory)
    {
        pMemory->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pMemory, 0);
        else
            sub_0000000140771F10(pMemory, 0);
    }
    __forceinline ~TextRef_1409420D0()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            Delete(pShared);
    }
    const char* c_str() const { return pShared ? pShared->c_str() : nullptr; }
};

struct Value_1409420D0
{
    int n0;                                     // 0x00
    unsigned char nType;                        // 0x04
};
void sub_00000001407DBB70(void* pObject);   // 0x00000001407DBB70

// An owning pointer to a parsed value.
struct ValuePtr_1409420D0
{
    Value_1409420D0* p;                         // 0x00

    ValuePtr_1409420D0() : p(nullptr) {}
    ValuePtr_1409420D0(Value_1409420D0* pValue) : p(pValue) {}
    ValuePtr_1409420D0(ValuePtr_1409420D0&& tOther) : p(tOther.p) { tOther.p = nullptr; }
    ~ValuePtr_1409420D0()
    {
        if (p)
            sub_00000001407DBB70(p);
    }
};
void sub_00000001407DD150();   // 0x00000001407DD150
ValuePtr_1409420D0 sub_00000001407E18A0(const char* szText, void (*pCallback)());   // 0x00000001407E18A0

struct Parser_1409420D0
{
    ValuePtr_1409420D0 Parse(TextRef_1409420D0 tText);
};

// Parses the text into a value; no text and a value of type 4 (an error) give nothing.
// 0x00000001409420D0
ValuePtr_1409420D0 Parser_1409420D0::Parse(TextRef_1409420D0 tText)
{
    if (const char* szText = tText.c_str())
    {
        ValuePtr_1409420D0 pValue = sub_00000001407E18A0(tText.pShared->c_str(), sub_00000001407DD150);
        if (pValue.p->nType != 4)
            return pValue;
    }
    return ValuePtr_1409420D0();
}
