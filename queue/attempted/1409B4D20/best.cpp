extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// A counted string: the text follows the header, or is outside when the length's top bit is set.
struct SharedText_1409B4D20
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
struct TextRef_1409B4D20
{
    SharedText_1409B4D20* pShared;              // 0x00

    __forceinline static void Delete(SharedText_1409B4D20* pMemory)
    {
        pMemory->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pMemory, 0);
        else
            sub_00000001407E3030(pMemory, 0);
    }
    __forceinline ~TextRef_1409B4D20()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            Delete(pShared);
    }
    const char* c_str() const { return pShared ? pShared->c_str() : nullptr; }
};

struct Value_1409B4D20
{
    int n0;                                     // 0x00
    unsigned char nType;                        // 0x04
};
void sub_000000014084CCB0(void* pObject);   // 0x000000014084CCB0

// An owning pointer to a parsed value.
struct ValuePtr_1409B4D20
{
    Value_1409B4D20* p;                         // 0x00

    ValuePtr_1409B4D20() : p(nullptr) {}
    ValuePtr_1409B4D20(Value_1409B4D20* pValue) : p(pValue) {}
    ValuePtr_1409B4D20(ValuePtr_1409B4D20&& tOther) : p(tOther.p) { tOther.p = nullptr; }
    ~ValuePtr_1409B4D20()
    {
        if (p)
            sub_000000014084CCB0(p);
    }
};
void sub_000000014084E290();   // 0x000000014084E290
ValuePtr_1409B4D20 sub_0000000140852A50(const char* szText, void (*pCallback)());   // 0x0000000140852A50

struct Parser_1409B4D20
{
    ValuePtr_1409B4D20 Parse(TextRef_1409B4D20 tText);
};

// Parses the text into a value; no text and a value of type 4 (an error) give nothing.
// 0x00000001409B4D20
ValuePtr_1409B4D20 Parser_1409B4D20::Parse(TextRef_1409B4D20 tText)
{
    if (const char* szText = tText.c_str())
    {
        ValuePtr_1409B4D20 pValue = sub_0000000140852A50(tText.pShared->c_str(), sub_000000014084E290);
        if (pValue.p->nType != 4)
            return pValue;
    }
    return ValuePtr_1409B4D20();
}
