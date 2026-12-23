extern "C" unsigned long long strlen(const char* sz);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(strlen)

// SKILLDESC_BuildPropText (1.14d 0x004E6410, body from Iblis-Codex), D2R form: builds an item's set-property text into
// a 1024-byte buffer and appends it to szText; with szExtra, the extra text goes in before the buffer's last line,
// between localized "newline" and "KeyComma" strings.

struct D2UnitStrc;
struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0() {}
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
inline const char* D2LANG_GetString(StringView_1401EB9D0 tKey)
{
    return (const char*)sub_00000001404C3C50(&tKey);
}
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20

// A value that may be absent; the callee that takes it by value clears it when done.
struct Optional_14022DED0
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08

    Optional_14022DED0(const Optional_14022DED0& other)
    {
        bHasValue = other.bHasValue;
        if (bHasValue)
            nValue = other.nValue;
    }
    ~Optional_14022DED0() { bHasValue = false; }
};

void sub_000000014022D720(D2UnitStrc* pUnit, char* szOut, int nSize, int bQuantity, int nState, int nState2, int nFlag, int bNewline, void* pContext, Optional_14022DED0 tOption);   // 0x000000014022D720

// non-original: the link inlined 0x0000000140BC5F20 (strlcat) at these calls; this is its body.
inline unsigned long long Strlcat(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nDestLength = strlen(szDest);
    unsigned long long nRoom = nSize > nDestLength ? nSize - nDestLength : 0;
    char* pEnd = szDest + nDestLength;
    unsigned long long nSourceLength = strlen(szSource);
    if (nRoom)
    {
        unsigned long long nCopy = nSourceLength < nRoom - 1 ? nSourceLength : nRoom - 1;
        memcpy(pEnd, szSource, nCopy);
        pEnd[nCopy] = 0;
    }
    return nSourceLength + nDestLength;
}

// 0x000000014022DED0
void sub_000000014022DED0(D2UnitStrc* pItem, char* szText, int nUnused, bool bNewline, const char* szExtra, void* pContext, Optional_14022DED0 tOption)
{
    char szBuffer[1024] = {};
    sub_000000014022D720(pItem, szBuffer, 1024, 1, 0, 0xAB, 0x40, bNewline, pContext, tOption);

    const unsigned long long nLength = strlen(szBuffer);
    if (!szExtra)
        goto append;
    if (!nLength)
        goto append;

    unsigned long long i = nLength >= 2 ? nLength - 2 : 0;
    while (i > 0)
    {
        if (szBuffer[i] == '\n')
            break;
        --i;
    }

    if (i <= 0)
    {
        sub_0000000140BC5F20(szText, 0x400, szExtra);
        Strlcat(szText, 0x400, szBuffer);
        return;
    }

    const char* szNewline = D2LANG_GetString(StringView_1401EB9D0("newline", 7));
    const char* szComma = D2LANG_GetString(StringView_1401EB9D0("KeyComma", 8));
    szBuffer[i] = 0;
    Strlcat(szText, 0x400, szBuffer);
    sub_0000000140BC5F20(szText, 0x400, szNewline);
    sub_0000000140BC5F20(szText, 0x400, szExtra);
    if (szBuffer[nLength - 1] == '\n')
        szBuffer[nLength - 1] = 0;
    sub_0000000140BC5F20(szText, 0x400, &szBuffer[i + 1]);
    sub_0000000140BC5F20(szText, 0x400, szComma);
    sub_0000000140BC5F20(szText, 0x400, szNewline);
    return;
append:
    Strlcat(szText, 0x400, szBuffer);
}
