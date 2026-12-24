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
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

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

struct StringView_140A384C0
{
    const char* pData;
    unsigned long long nSize;
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
unsigned long long sub_0000000140A384C0(const StringView_140A384C0* pView, const char* szSet, unsigned long long nPos);   // 0x0000000140A384C0
extern const char* const g_000000014162AA40;   // 0x000000014162AA40

// find_last_not_of on a {data, size} view: the last position at or before nPos whose character is not in szSet.
inline unsigned long long FindLastNotOf_141455ED0(const StringView_140A384C0* pView, const char* szSet, unsigned long long nPos)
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

inline void InitEmpty_141455ED0(String_1400357E0* pString)
{
    pString->nSize = 0;
    pString->pData = pString->aBuffer;
    pString->nCapacity = 0x800000000000000Full;
    pString->pData[0] = 0;
}

// Trims the whitespace set from both ends of a view into a new engine string.
// 0x0000000141455ED0
String_1400357E0* sub_0000000141455ED0(String_1400357E0* pOut, const StringView_140A384C0* pText)
{
    unsigned long long nLast = FindLastNotOf_141455ED0(pText, g_000000014162AA40, (unsigned long long)-1);
    String_1400357E0 tRight;
    if (nLast != (unsigned long long)-1)
    {
        unsigned long long nLength = nLast + 1;
        if (pText->nSize == nLength)
            sub_000000014005CDB0(&tRight, pText->pData, pText->nSize);
        else
        {
            if (pText->nSize <= nLength)
                nLength = pText->nSize;
            sub_000000014005CDB0(&tRight, pText->pData, nLength);
        }
    }
    else
    {
        InitEmpty_141455ED0(&tRight);
    }
    unsigned long long nFirst = sub_0000000140A384C0((const StringView_140A384C0*)&tRight, g_000000014162AA40, 0);
    if (nFirst != (unsigned long long)-1)
        sub_000000014005CDB0(pOut, tRight.pData + nFirst, tRight.nSize - nFirst);
    else
        InitEmpty_141455ED0(pOut);
    return pOut;
}
