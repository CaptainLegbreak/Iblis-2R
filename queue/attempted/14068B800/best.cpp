struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_0000000140037770
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];         // 0x18

    ~String_0000000140037770()
    {
        if ((nCapacity & 0x8000000000000000ULL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
String_0000000140037770* sub_0000000140BC5040(String_0000000140037770* pResult, int nValue);   // 0x0000000140BC5040
// iblis: differs the result pointer is returned in rax and this caller reads the text through it

struct StringView_14068B800
{
    const char* pData;
    unsigned long long nSize;
};

struct Panel_14068B800
{
    char pad0000[0x12C8];
    int nMaximum;          // 0x12C8
    int nMinimum;          // 0x12CC
    char pad12D0[0x14];
    int nValue;            // 0x12E4
    bool bShown;           // 0x12E8

    void SetValue(int nNew);
};

template <class T>
inline const T& Clamp_14068B800(const T& tValue, const T& tLow, const T& tHigh)
{
    if (tValue < tLow)
        return tLow;
    return tHigh < tValue ? tHigh : tValue;
}

void sub_0000000140682400(Panel_14068B800* pPanel, StringView_14068B800 tText);   // 0x0000000140682400

// Clamps a new value into the panel's range and stores it; the first time, also shows it as text.
// 0x000000014068B800
void Panel_14068B800::SetValue(int nNew)
{
    nValue = Clamp_14068B800(nNew, nMinimum, nMaximum);
    if (!bShown)
    {
        bShown = true;
        String_0000000140037770 tText;
        String_0000000140037770* pText = sub_0000000140BC5040(&tText, nValue);
        StringView_14068B800 tView = { pText->pData, pText->nSize };
        sub_0000000140682400(this, tView);
    }
}
