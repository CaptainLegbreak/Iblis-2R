extern "C" void* __cdecl memmove(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

struct StringView_14075E350
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_14075E350(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    char* begin() { return pData; }
    char* end() { return pData + nSize; }
    bool empty() const { return nSize == 0; }
    char& front() { return *pData; }
    char& back() { return pData[nSize - 1]; }
    unsigned long long find(char c, unsigned long long nStart) const
    {
        for (unsigned long long n = nStart; n < nSize; ++n)
        {
            if (pData[n] == c)
                return n;
        }
        return (unsigned long long)-1;
    }
    void erase(unsigned long long nPos, unsigned long long nCount)
    {
        unsigned long long nTake = nSize - nPos;
        if (nTake > nCount)
            nTake = nCount;
        nCount = nTake;
        if (nCount)
        {
            const unsigned long long nNew = nSize - nCount;
            const unsigned long long nMove = nNew - nPos;
            if (nMove)
                memmove(pData + nPos, pData + nPos + nCount, nMove);
            pData[nNew] = 0;
            nSize = nNew;
        }
    }
    int Compare(const char* p, unsigned long long nOther) const
    {
        const unsigned long long n = nOther < nSize ? nOther : nSize;
        if (n)
        {
            const int nOrder = memcmp(pData, p, n);
            if (nOrder)
                return nOrder;
        }
        return (int)nSize - (int)nOther;
    }
    bool operator!=(const String_1400357E0& t) const { return Compare(t.pData, t.nSize) != 0; }
};
char* sub_00000001401ED1C0(String_1400357E0* pString, char* pFirst, char* pLast);   // 0x00000001401ED1C0

struct Array_14005CC40
{
    String_1400357E0* pData;                // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40
struct StringArray_14005CB50 : Array_14005CC40
{
    StringArray_14005CB50(const StringArray_14005CB50&);
    ~StringArray_14005CB50() { sub_000000014005CC40(this); }
    String_1400357E0& operator[](unsigned long long n) { return pData[n]; }
};
StringArray_14005CB50 sub_000000014075E350(const StringView_14075E350& tText, char cSeparator, bool bSkipEmpty);   // 0x000000014075E350

struct Owner_14075CAD0
{
    char aUnk0x00[0x38];                    // 0x00
    String_1400357E0 tText;                 // 0x38
};
extern Owner_14075CAD0* g_0000000141E0B618;   // 0x0000000141E0B618

struct CVar_14075DB60
{
    const char* szName;                     // 0x00
    char aUnk0x08[0x70];                    // 0x08
    unsigned int nFlags;                    // 0x78
    int nRevision;                          // 0x7C
    float fMin;                             // 0x80
    float fMax;                             // 0x84
    String_1400357E0 tValue;                // 0x88

    bool HasFlag(unsigned int n) const { return (nFlags & n) != 0; }
};
void sub_000000014075DC40(CVar_14075DB60* pCVar, const char* szValue);   // 0x000000014075DC40
int sub_0000000140B4BC10(const char* szFirst, const char* szSecond);   // 0x0000000140B4BC10
void sub_000000014009F9C0(const char* szFormat, ...);   // 0x000000014009F9C0

struct IsBlank
{
    bool operator()(char c) const { return c == ' ' || c == '\n'; }
};
// Takes the spaces and line ends out of a string.
inline char* RemoveBlanks(char* pFirst, char* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        const char c = *pFirst;
        if (c == ' ' || c == '\n')
        {
            char* pOut = pFirst;
            while (++pFirst != pLast)
            {
                const char c = *pFirst;
                if (!(c == ' ' || c == '\n'))
                    *pOut++ = c;
            }
            return pOut;
        }
    }
    return pFirst;
}
inline char* sName(String_1400357E0& t) { return t.pData; }
inline void Erase(String_1400357E0& t, char* pFirst, char* pLast)
{
    if (pFirst != pLast)
        sub_00000001401ED1C0(&t, pFirst, pLast);
}
inline void StripBlanks(String_1400357E0& t)
{
    Erase(t, RemoveBlanks(t.begin(), t.end()), t.end());
}

// Looks for a cvar in the text of the settings file, one "name=value" a line, and sets it to what stands there.
// 0x000000014075C880
void sub_000000014075C880(CVar_14075DB60* pCVar)
{
    if (!pCVar->HasFlag(1))
        return;
    String_1400357E0& tText = g_0000000141E0B618->tText;
    if (tText.empty())
        return;
    if (tText.back() != '\n')
        tText.append("\n", 1);
    unsigned long long nStart = 0;
    for (;;)
    {
        const unsigned long long nEnd = tText.find('\n', nStart + 1);
        if (nEnd == (unsigned long long)-1)
            break;
        StringArray_14005CB50 tParts = sub_000000014075E350(StringView_14075E350(tText.pData + nStart, nEnd - nStart), '=', true);
        if (tParts.nCount == 2)
        {
            String_1400357E0* pParts = tParts.pData;
            StripBlanks(pParts[0]);
            if (pParts[0].front() == '#')
            {
                nStart = nEnd + 1;
                continue;
            }
            while (!pParts[1].empty() && *pParts[1].begin() == ' ')
                pParts[1].erase(0, 1);
            const char* const szName = pCVar->szName;
            if (!sub_0000000140B4BC10(szName, pParts[0].pData))
            {
                if (pCVar->tValue != pParts[1])
                    sub_000000014009F9C0("# Loaded %s from file with value %s\n", szName, pParts[1].pData);
                sub_000000014075DC40(pCVar, pParts[1].pData);
                break;
            }
        }
        nStart = nEnd + 1;
    }
}
