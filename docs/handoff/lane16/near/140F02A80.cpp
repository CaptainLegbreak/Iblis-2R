// 0x0000000140F02A80  turn a string into an identifier in place: trim spaces at both ends, and replace every
// character that can't start (first) or continue (rest) an identifier with '_'
extern const unsigned short g_0000000141CF8320[256];   // 0x0000000141CF8320

struct StringData_0000000140F02A80
{
    char unk0x00[0x10];
    int nCapacity;   // 0x10: negative when the characters live on the heap; low 30 bits are the length
    char unk0x14[0x0C];
    char aInline[0x08];   // 0x20: the characters, or the heap pointer to them
};

inline char* Chars_0000000140F02A80(StringData_0000000140F02A80* pData)
{
    char* sz = pData->aInline;
    if (pData->nCapacity < 0)
        sz = *(char**)sz;
    return sz;
}

inline unsigned int Length_0000000140F02A80(StringData_0000000140F02A80* pData)
{
    return pData ? pData->nCapacity & 0x3FFFFFFF : 0;
}
__forceinline char First_0000000140F02A80(char c) { return (g_0000000141CF8320[(unsigned char)c] & 0x800) == 0 ? '_' : c; }
__forceinline char Next_0000000140F02A80(char c) { return (g_0000000141CF8320[(unsigned char)c] & 0x880) == 0 ? '_' : c; }

// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_0000000140F02A80(const StringData_0000000140F02A80* p)
{
    const char* pText = nullptr;
    if (p)
    {
        pText = p->aInline;
        if (p->nCapacity < 0)
            pText = *(const char* const*)pText;
    }
    return pText;
}
// Tells whether a shared text has any characters.
__forceinline bool HasText_0000000140F02A80(const StringData_0000000140F02A80* p)
{
    const char* pText = Data_0000000140F02A80(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}
struct String_0000000140F02A80
{
    StringData_0000000140F02A80* pData;
};

void sub_0000000140773EC0(String_0000000140F02A80* pString);   // 0x0000000140773EC0
void sub_0000000140773B60(String_0000000140F02A80* pString);   // 0x0000000140773B60

// 0x0000000140F02A80
void sub_0000000140F02A80(String_0000000140F02A80* pString)
{
    if (!HasText_0000000140F02A80(pString->pData))
        return;
    sub_0000000140773EC0(pString);
    StringData_0000000140F02A80* pData = pString->pData;
    char* pOut = Chars_0000000140F02A80(pData);
    unsigned int nLength = Length_0000000140F02A80(pData);
    const char* pBegin = pOut;
    const char* pEnd = pOut + nLength;
    while ((g_0000000141CF8320[(unsigned char)*pBegin] & 0x40) && pBegin < pEnd)
        ++pBegin;
    while (pEnd > pBegin && (g_0000000141CF8320[(unsigned char)pEnd[-1]] & 0x40))
        --pEnd;
    if (pBegin < pEnd)
    {
        unsigned char c = *pBegin++;
        *pOut++ = (g_0000000141CF8320[c] & 0x800) == 0 ? '_' : c;
        while (pBegin < pEnd)
        {
            c = *pBegin++;
            *pOut++ = (g_0000000141CF8320[c] & 0x880) == 0 ? '_' : c;
        }
    }
    *pOut = 0;
    sub_0000000140773B60(pString);
}
