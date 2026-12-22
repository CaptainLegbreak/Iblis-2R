// 0x0000000140F86DB0  turn a string into an identifier in place: trim spaces at both ends, and replace every
// character that can't start (first) or continue (rest) an identifier with '_'
extern const unsigned short g_0000000141DE7530[256];   // 0x0000000141DE7530

struct StringData_0000000140F86DB0
{
    char unk0x00[0x10];
    int nCapacity;   // 0x10: negative when the characters live on the heap; low 30 bits are the length
    char unk0x14[0x0C];
    char aInline[0x08];   // 0x20: the characters, or the heap pointer to them
};

inline char* Chars_0000000140F86DB0(StringData_0000000140F86DB0* pData)
{
    char* sz = pData->aInline;
    if (pData->nCapacity < 0)
        sz = *(char**)sz;
    return sz;
}

inline unsigned int Length_0000000140F86DB0(StringData_0000000140F86DB0* pData)
{
    if (!pData)
        return 0;
    return pData->nCapacity & 0x3FFFFFFF;
}

struct String_0000000140F86DB0
{
    StringData_0000000140F86DB0* pData;
};

void sub_00000001407E4FE0(String_0000000140F86DB0* pString);   // 0x00000001407E4FE0
void sub_00000001407E4C80(String_0000000140F86DB0* pString);   // 0x00000001407E4C80

// 0x0000000140F86DB0
void sub_0000000140F86DB0(String_0000000140F86DB0* pString)
{
    if (!pString->pData)
        return;
    const char* sz = Chars_0000000140F86DB0(pString->pData);
    if (!sz || !*sz)
        return;
    sub_00000001407E4FE0(pString);
    StringData_0000000140F86DB0* pData = pString->pData;
    char* pOut = Chars_0000000140F86DB0(pData);
    unsigned int nLength = Length_0000000140F86DB0(pData);
    const char* pBegin = pOut;
    const char* pEnd = pOut + nLength;
    while ((g_0000000141DE7530[(unsigned char)*pBegin] & 0x40) && pBegin < pEnd)
        ++pBegin;
    while (pEnd > pBegin && (g_0000000141DE7530[(unsigned char)pEnd[-1]] & 0x40))
        --pEnd;
    if (pBegin < pEnd)
    {
        unsigned char c = *pBegin++;
        *pOut++ = (g_0000000141DE7530[c] & 0x800) ? c : '_';
        while (pBegin < pEnd)
        {
            c = *pBegin++;
            *pOut++ = (g_0000000141DE7530[c] & 0x880) ? c : '_';
        }
    }
    *pOut = 0;
    sub_00000001407E4C80(pString);
}
