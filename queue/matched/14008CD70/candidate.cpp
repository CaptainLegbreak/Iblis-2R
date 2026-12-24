// The separator between the target health bar's numbers: the coloured "TargetHealthBarTextSeparator" text when the
// numbers are shown, a single space otherwise.
#include <cstring>

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: the inline buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0(const char* pText)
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

struct StringView_1401A9400
{
    const char* data;
    unsigned long long size;
};

struct UI
{
    char aUnknown000[0xB9];
    bool bEnabled;                            // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328

void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
char* sub_000000014008C9F0(char* text, int color);   // 0x000000014008C9F0

inline void Copy(char* out, const char* text, unsigned long long capacity)
{
    unsigned long long length = strlen(text);
    unsigned long long size = length < capacity - 1 ? length : capacity - 1;
    memcpy(out, text, size);
    out[size] = 0;
}

// 0x000000014008CD70
String_1400357E0 sub_000000014008CD70()
{
    const bool bShown = g_0000000141E076A8 ? g_0000000141E076A8->bEnabled : g_0000000141DEF328 > 0.0f;
    if (bShown)
    {
        StringView_1401A9400 view{ "TargetHealthBarTextSeparator", 28 };
        char szText[1024];
        Copy(szText, (const char*)sub_0000000140477D70(&view), 1024);
        sub_000000014008C9F0(szText, 5);
        return String_1400357E0(szText);
    }
    return String_1400357E0(" ");
}
