struct Entry_14047E1D0
{
    void* nId;                           // 0x000
    const char* szName;                     // 0x008
    char pad010[0x110];
    const char* szText;                     // 0x120
    char pad128[0x410];
    void* nTime;                             // 0x538
};
struct Array_141525470
{
    Entry_14047E1D0* pData;                 // 0x00
    unsigned long long nCount;               // 0x08

    Entry_14047E1D0* begin() { return pData; }
    Entry_14047E1D0* end() { return pData + nCount; }
    void Clear();
};
extern Array_141525470 g_000000014190A440;   // 0x000000014190A440
void sub_000000014047E150(Entry_14047E1D0* pFirst, Entry_14047E1D0* pLast);   // 0x000000014047E150
// iblis: differs the entries, by the fields that this unit reads
inline void Array_141525470::Clear()
{
    sub_000000014047E150(begin(), end());
    nCount = 0;
}

struct String_1400357E0
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_1400357E0();   // 0x00000001400C3E20
    ~String_1400357E0();   // 0x000000014005FB00
};
struct Unk14047AB50
{
    String_1400357E0 aStrings[16];          // 0x000
    unsigned char aData[0xE0];              // 0xB80
    int nC60;                               // 0xC60
    int aC64[16];                           // 0xC64
    void* pCA8;                             // 0xCA8

    Unk14047AB50() : aData(), nC60(0), aC64(), pCA8(nullptr) {}
};
void sub_000000014047BEE0(void* p1, void* nId, const char* szName, const char* szText, void* p5, Unk14047AB50* pArguments, void* p7, bool b8);   // 0x000000014047BEE0

// The chosen character's place in its list; bValid tells whether there is one.
struct Selection_14047D860
{
    unsigned long long nIndex;              // 0x00
    bool bValid;                            // 0x08

    void Set(unsigned long long n)
    {
        nIndex = n;
        bValid = true;
    }
};
extern Selection_14047D860 g_0000000141D26548;   // 0x0000000141D26548
extern unsigned long long g_0000000141D26560;   // 0x0000000141D26560
// iblis: differs the whole count; the other units read its low half
extern bool g_0000000141C813CA;   // 0x0000000141C813CA
extern bool g_0000000141C813CB;   // 0x0000000141C813CB

// The loop that runs once is non-original: it keeps the order in which the arguments are read.
__forceinline void AddEntry(void* p, void* nId, const char* szName, const char* szText, void* p5, Unk14047AB50& tArguments)
{
    for (int nOnce = 1; nOnce; --nOnce) {}
    sub_000000014047BEE0(p, nId, szName, szText, p5, &tArguments, nullptr, false);
}

// Makes the list of offline characters anew from the entries that were read, and keeps the chosen place inside it.
// 0x000000014047A970
void sub_000000014047A970()
{
    Entry_14047E1D0* pEntry = g_000000014190A440.begin();
    g_0000000141D26560 = 0;
    Entry_14047E1D0* const pLast = g_000000014190A440.end();
    for (; pEntry != pLast; ++pEntry)
    {
        Unk14047AB50 tArguments;
        AddEntry(0, pEntry->nId, pEntry->szName, pEntry->szText, pEntry->nTime, tArguments);
    }

    if (g_0000000141D26560 != 0)
    {
        if (g_0000000141D26548.bValid)
        {
            if (g_0000000141D26548.nIndex >= g_0000000141D26560)
                g_0000000141D26548.nIndex = g_0000000141D26560 - 1;
        }
        else
        {
            g_0000000141D26548.Set(0);
        }
    }
    else
    {
        g_0000000141D26548.bValid = false;
    }
    sub_000000014047E150(g_000000014190A440.pData, g_000000014190A440.pData + g_000000014190A440.nCount);
    g_000000014190A440.nCount = 0;
    g_0000000141C813CA = true;
    g_0000000141C813CB = true;
}
