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
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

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

struct StringView_140AB22B0
{
    const char* pData;
    unsigned long long nSize;
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
unsigned long long sub_0000000140AB22B0(const StringView_140AB22B0* pView, const char* szSet, unsigned long long nPos);   // 0x0000000140AB22B0
extern const char* const g_0000000141716780;   // 0x0000000141716780

// find_last_not_of on a {data, size} view: the last position at or before nPos whose character is not in szSet.
inline unsigned long long FindLastNotOf_1414E4500(const StringView_140AB22B0* pView, const char* szSet, unsigned long long nPos)
{
    unsigned long long nCount = *szSet ? strlen(szSet) : 0;
    const char* pData = pView->pData;
    unsigned long long nSize = pView->nSize;
    if (nSize < nPos)
        nPos = nSize;
    if (nCount == 0)
        return nPos;
    if (nSize == 0)
        return (unsigned long long)-1;
    if (nPos >= nSize - 1)
        nPos = nSize - 1;
    for (;; --nPos)
    {
        for (unsigned long long i = 0;; ++i)
        {
            if (i >= nCount)
                return nPos;
            if (pData[nPos] == szSet[i])
                break;
        }
        if (nPos == 0)
            return (unsigned long long)-1;
    }
}

inline void InitEmpty_1414E4500(String_140035890* pString)
{
    pString->nSize = 0;
    pString->pData = pString->aBuffer;
    pString->nCapacity = 0x800000000000000Full;
    pString->pData[0] = 0;
}

// Trims the whitespace set from both ends of a view into a new engine string.
// 0x00000001414E4500
String_140035890* sub_00000001414E4500(String_140035890* pOut, const StringView_140AB22B0* pText)
{
    unsigned long long nLast = FindLastNotOf_1414E4500(pText, g_0000000141716780, (unsigned long long)-1);
    String_140035890 tRight;
    if (nLast != (unsigned long long)-1)
    {
        unsigned long long nLength = nLast + 1;
        if (pText->nSize == nLength)
            sub_000000014005CDA0(&tRight, pText->pData, pText->nSize);
        else
        {
            if (pText->nSize <= nLength)
                nLength = pText->nSize;
            sub_000000014005CDA0(&tRight, pText->pData, nLength);
        }
    }
    else
    {
        InitEmpty_1414E4500(&tRight);
    }
    unsigned long long nFirst = sub_0000000140AB22B0((const StringView_140AB22B0*)&tRight, g_0000000141716780, 0);
    if (nFirst != (unsigned long long)-1)
        sub_000000014005CDA0(pOut, tRight.pData + nFirst, tRight.nSize - nFirst);
    else
        InitEmpty_1414E4500(pOut);
    return pOut;
}
