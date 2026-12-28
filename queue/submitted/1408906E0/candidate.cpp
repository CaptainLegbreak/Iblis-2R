#include <cstring>

template <class T> static __forceinline const T& Min(const T& a, const T& b) { return b < a ? b : a; }

// A string with a buffer of its own; the capacity's top bit marks that buffer.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
String_1400357E0* sub_000000014005ECC0(String_1400357E0* pString, const char* pFormat, ...);   // 0x000000014005ECC0

unsigned long long sub_00000001400A0030(const char* pText, unsigned long long nLength, const char* pFind, unsigned long long nFrom, unsigned long long nFind);   // 0x00000001400A0030

// A piece of text.
struct Text
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline Text(const char* p, unsigned long long n) : pData(p), nSize(n) {}
    __forceinline Text(const char* sz) : pData(sz), nSize(*sz ? strlen(sz) : 0) {}
    __forceinline unsigned long long Find(const Text& tFind, unsigned long long nFrom) const { return sub_00000001400A0030(pData, nSize, tFind.pData, nFrom, tFind.nSize); }
    __forceinline unsigned long long FindLastOf(const char* pSet, unsigned long long nPos, unsigned long long nCount) const
    {
        const unsigned long long nEnd = nSize;
        if (nEnd < nPos)
            nPos = nEnd;
        if (nEnd == 0)
            return ~0ull;
        const unsigned long long nLast = nEnd - 1;
        nPos = nPos >= nLast ? nLast : nPos;
        for (;; --nPos)
        {
            for (unsigned long long i = 0; i < nCount; ++i)
            {
                if (pData[nPos] == pSet[i])
                    return nPos;
            }
            if (nPos == 0)
                return ~0ull;
        }
    }
    __forceinline unsigned long long RFind(char c, unsigned long long nPos = ~0ull) const { return FindLastOf(&c, nPos, 1); }
};

static __forceinline void Append(String_1400357E0& s, const char* p, const char* pEnd) { s.append(p, pEnd - p); }
unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90
static __forceinline unsigned int HashPath(const char* szText, unsigned int nHash)
{
    return *szText
        ? sub_00000001400C5D90(szText + 1, (nHash ^ (unsigned char)((unsigned char)(*szText - 'A') <= 25 ? *szText + 32 : *szText)) * 0x1000193)
        : nHash;
}

// What the game knows of a model file, sorted by the hash of its path.
struct sub_00000001408909E0_Entry
{
    unsigned int nKey;                      // 0x00
    char aUnk04[0x18];
    unsigned char nLods;                    // 0x1C  bit n + 1: there is a file for level of detail n
    char aUnk1D[0xB];
    unsigned char nFlags;                   // 0x28
    char aUnk29[3];
};
// A pointer kept as the distance from its own address.
template <class T> struct RelPtr
{
    int nOffset;

    __forceinline T* Get() const { return (T*)((char*)this + nOffset); }
};
struct sub_00000001408909E0_Table
{
    unsigned int nCount;                    // 0x00
    RelPtr<sub_00000001408909E0_Entry> tEntries;   // 0x04

    __forceinline sub_00000001408909E0_Entry* End() const { return tEntries.Get() + nCount; }
};
sub_00000001408909E0_Entry* sub_00000001408909E0(sub_00000001408909E0_Table* pTable, unsigned int nKey);   // 0x00000001408909E0

struct Models_1408906E0
{
    char aUnk00[0xD0];
    unsigned char nLod;                     // 0xD0
    unsigned char nLodOther;                // 0xD1
    char aUnkD2[6];
    sub_00000001408909E0_Table* pTable;     // 0xD8
};
struct Result_1408906E0
{
    signed char nLod;                       // 0x000
    String_1400357E0 sBase;                 // 0x008
    String_1400357E0 sPath;                 // 0x0C0
    bool bKnown;                            // 0x178
};
static __forceinline unsigned int HexDigit(char c)
{
    if ((unsigned int)(c - '0') <= 9)
        return c - '0';
    if ((unsigned int)(c - 'a') <= 5)
        return c - 'a' + 10;
    if ((unsigned int)(c - 'A') <= 5)
        return c - 'A' + 10;
    return 0;
}

// Finds the level of detail of a model file: the one its name carries, or the best one there is up to the level asked for.
// 0x00000001408906E0
bool sub_00000001408906E0(Models_1408906E0* pModels, const char* szPath, int nLod, Result_1408906E0* pResult)
{
    const unsigned long long nPath = *szPath ? strlen(szPath) : 0;
    const Text tPath(szPath, nPath);
    const char szLod[] = "_lod";
    if (tPath.nSize)
    {
        sub_00000001408909E0_Table* const pTable = pModels->pTable;
        const sub_00000001408909E0_Entry* const pEntry = sub_00000001408909E0(pTable, HashPath(szPath, 0x811C9DC5));
        pResult->bKnown = pEntry != pTable->End();
        const unsigned long long nDot = tPath.RFind('.');
        if (nLod < 0)
        {
            unsigned char n = pModels->nLod;
            if (pEntry->nFlags & 0x33)
                n = pModels->nLodOther;
            nLod = n;
        }
        nLod = Min<unsigned int>((unsigned char)nLod, 4);
        const unsigned long long nFound = tPath.Find(Text(szLod), nDot - 5);
        if (nFound == nDot - 5)
        {
            pResult->sPath.assign(tPath.pData, tPath.nSize);
            pResult->sBase.append(tPath.pData, nFound);
            Append(pResult->sBase, tPath.pData + nDot, tPath.pData + tPath.nSize);
            pResult->nLod = HexDigit((szPath + strlen(szLod))[nFound]);
            return true;
        }
        pResult->sBase.assign(tPath.pData, tPath.nSize);
        if (pResult->bKnown)
        {
            const unsigned char nLods = pEntry->nLods;
            for (int i = nLod; i >= 0; --i)
            {
                if (nLods & (unsigned char)(1 << (i + 1)))
                {
                    pResult->sPath.append(tPath.pData, nDot);
                    sub_000000014005ECC0(&pResult->sPath, "%s%d", szLod, i);
                    Append(pResult->sPath, tPath.pData + nDot, tPath.pData + tPath.nSize);
                    pResult->nLod = i;
                    return true;
                }
            }
        }
    }
    pResult->sBase.assign(tPath.pData, tPath.nSize);
    pResult->sPath.assign(tPath.pData, tPath.nSize);
    pResult->nLod = -1;
    return false;
}
