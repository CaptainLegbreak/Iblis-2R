#include <string.h>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: the inline buffer
    char aBuffer[16];                       // 0x18

    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400(const char* szText) : pData(szText)
    {
        unsigned long long nLength = 0;
        if (*szText)
            nLength = strlen(szText);
        nSize = nLength;
    }
};

String_1400357E0 sub_000000014008CD70();   // 0x000000014008CD70
char* sub_000000014008C9F0(char* text, int color);   // 0x000000014008C9F0
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80

extern void* g_00000001419018F8;   // 0x00000001419018F8
extern char g_0000000141DDF020[0x100];   // 0x0000000141DDF020

// 0x140BC5EC0 where the link inlined it: copies a string, cut to the buffer.
__forceinline void CopyString(char* pDst, unsigned long long nSize, const char* pSrc)
{
    unsigned long long nLength = strlen(pSrc);
    if (nSize)
    {
        --nSize;
        unsigned long long nCopy = nLength < nSize ? nLength : nSize;
        memcpy(pDst, pSrc, nCopy);
        pDst[nCopy] = 0;
    }
}
// The text behind the last "[xx]" tag, or the whole text when it has none.
inline const char* SkipTag(const char* szText)
{
    unsigned long long n = strlen(szText);
    while (n && szText[n] != ']')
        --n;
    if (szText[n] == ']' && n >= 3 && szText[n - 3] == '[')
        return szText + n + 1;
    return szText;
}
inline const char* GetNameText(const char* szName)
{
    return SkipTag((const char*)sub_0000000140477D70(&StringView_1401A9400(szName)));
}

// Builds a name into g_0000000141DDF020: the localized string named szName (from its closing "[xx]" tag on, when it has
// one), a separator and string 0xC95; without a name only that string.
// 0x000000014016D820
bool sub_000000014016D820(void* pUnused, const char* szName)
{
    if (szName && *szName)
    {
        char szText[0x400];
        CopyString(szText, 0x400, GetNameText(szName));
        sub_000000014008C9F0(szText, 0);
        CopyString(g_0000000141DDF020, 0x100, szText);
        String_1400357E0 tSeparator = sub_000000014008CD70();
        sub_0000000140B4BB80(g_0000000141DDF020, 0x100, tSeparator.pData);
        CopyString(szText, 0x400, (const char*)sub_0000000140477C70(0xC95, g_00000001419018F8));
        sub_000000014008C9F0(szText, 0);
        sub_0000000140B4BB80(g_0000000141DDF020, 0x100, szText);
    }
    else
    {
        CopyString(g_0000000141DDF020, 0x100, (const char*)sub_0000000140477C70(0xC95, g_00000001419018F8));
    }
    return true;
}
