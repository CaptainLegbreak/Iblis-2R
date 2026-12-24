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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: the inline buffer
    char aBuffer[16];                       // 0x18

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0(const char* szText) : pData(szText)
    {
        unsigned long long nLength = 0;
        if (*szText)
            nLength = strlen(szText);
        nSize = nLength;
    }
};

String_140035890 sub_000000014009D440();   // 0x000000014009D440
char* sub_000000014009D100(char* text, int color);   // 0x000000014009D100
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20

extern void* g_00000001419F0968;   // 0x00000001419F0968
extern char g_0000000141ECE300[0x100];   // 0x0000000141ECE300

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
    return SkipTag((const char*)sub_00000001404C3C50(&StringView_1401EB9D0(szName)));
}

// Builds a name into g_0000000141ECE300: the localized string named szName (from its closing "[xx]" tag on, when it has
// one), a separator and string 0xC95; without a name only that string.
// 0x00000001401AB170
bool sub_00000001401AB170(void* pUnused, const char* szName)
{
    if (szName && *szName)
    {
        char szText[0x400];
        CopyString(szText, 0x400, GetNameText(szName));
        sub_000000014009D100(szText, 0);
        CopyString(g_0000000141ECE300, 0x100, szText);
        String_140035890 tSeparator = sub_000000014009D440();
        sub_0000000140BC5F20(g_0000000141ECE300, 0x100, tSeparator.pData);
        CopyString(szText, 0x400, (const char*)sub_00000001404C3B50(0xC95, g_00000001419F0968));
        sub_000000014009D100(szText, 0);
        sub_0000000140BC5F20(g_0000000141ECE300, 0x100, szText);
    }
    else
    {
        CopyString(g_0000000141ECE300, 0x100, (const char*)sub_00000001404C3B50(0xC95, g_00000001419F0968));
    }
    return true;
}
