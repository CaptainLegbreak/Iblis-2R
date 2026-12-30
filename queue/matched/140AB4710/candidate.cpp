#include <new>
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct IAllocator_140AB4FD0;
// A key and its value, both in the text they come from.
struct Element_140AB4FD0
{
    const char* szKey;                      // 0x00
    const char* szValue;                    // 0x08

    Element_140AB4FD0() : szKey(g_0000000141568C30), szValue(g_0000000141568C30) {}
};
struct Array_140AB4FD0
{
    IAllocator_140AB4FD0* pAllocator;       // 0x00
    Element_140AB4FD0* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    Element_140AB4FD0& Add();
};
void sub_0000000140AB4FD0(Array_140AB4FD0* pArray, unsigned int nMinCapacity);   // 0x0000000140AB4FD0
inline Element_140AB4FD0& Array_140AB4FD0::Add()
{
    if (nSize == nCapacity)
        sub_0000000140AB4FD0(this, nSize + 1);
    Element_140AB4FD0* const pNew = new (&pData[nSize]) Element_140AB4FD0;
    ++nSize;
    return *pNew;
}
struct Parser_140AB4710
{
    char pad00[0x28];
    Array_140AB4FD0 tValues;                // 0x28
    char pad40[0x18];
    unsigned int nLine;                     // 0x58
};
inline bool IsSpace(char c)
{
    return c == ' ' || (c >= '\t' && c <= '\r');
}
inline char* SkipSpaces(char* p)
{
    char c = *p;
    while (c && IsSpace(c)) c = *++p;
    return p;
}
// Ends the text before the spaces at its end.
inline void TrimEnd(char* pEnd, const char* const& szText)
{
    while (pEnd > szText)
    {
        --pEnd;
        if (!IsSpace(*pEnd))
            break;
        *pEnd = 0;
    }
}
inline const char* FindCharC(const char* p, int c)
{
    for (; *p != (char)c; ++p)
        if (!*p)
            return 0;
    return p;
}
inline char* FindChar(char* p, char c) { return const_cast<char*>(FindCharC(p, c)); }

// Reads a line of metadata, "key = value", and keeps both without the spaces around them.
// 0x0000000140AB4710
bool sub_0000000140AB4710(Parser_140AB4710* pParser, char* szLine, unsigned int nLength)
{
    char* szKey = szLine; while (*szKey && IsSpace(*szKey)) ++szKey;
    if (!*szKey)
        return true;
    Element_140AB4FD0& tValue = pParser->tValues.Add();
    tValue.szKey = szKey;
    char* const pEquals = FindChar(szKey, '=');
    if (!pEquals)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Missing equals ('=') for metadata value on line %u", pParser->nLine);
        return false;
    }
    TrimEnd(pEquals, tValue.szKey);
    *pEquals = 0;
    tValue.szValue = SkipSpaces(pEquals + 1);
    TrimEnd(szLine + nLength, tValue.szValue);
    return true;
}
