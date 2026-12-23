// The separator between the target health bar's numbers: the coloured "TargetHealthBarTextSeparator" text when the
// numbers are shown, a single space otherwise.
#include <cstring>

struct String_140035890
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEC0
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: the inline buffer
    char aBuffer[16];                       // 0x18

    String_140035890(const char* pText)
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = 0;
        const unsigned long long nLength = *pText ? strlen(pText) : 0;
        nCapacity = 0x8000000000000010ull;
        reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
};

struct StringView_1401EB9D0
{
    const char* data;
    unsigned long long size;
};

struct UI
{
    char aUnknown000[0xB9];
    bool bEnabled;                            // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590

void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
char* sub_000000014009D100(char* text, int color);   // 0x000000014009D100

inline void Copy(char* out, const char* text, unsigned long long capacity)
{
    unsigned long long length = strlen(text);
    unsigned long long size = length < capacity - 1 ? length : capacity - 1;
    memcpy(out, text, size);
    out[size] = 0;
}

// 0x000000014009D440
String_140035890 sub_000000014009D440()
{
    const bool bShown = g_0000000141EF6910 ? g_0000000141EF6910->bEnabled : g_0000000141EDE590 > 0.0f;
    if (bShown)
    {
        StringView_1401EB9D0 view{ "TargetHealthBarTextSeparator", 28 };
        char szText[1024];
        Copy(szText, (const char*)sub_00000001404C3C50(&view), 1024);
        sub_000000014009D100(szText, 5);
        return String_140035890(szText);
    }
    return String_140035890(" ");
}
