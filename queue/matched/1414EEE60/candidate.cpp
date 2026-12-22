// iblis: std:c++17
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct StringView_140AB22B0
{
    const char* pData;
    unsigned long long nSize;
};
unsigned long long sub_0000000140AB22B0(const StringView_140AB22B0* pView, const char* szSet, unsigned long long nPos);   // 0x0000000140AB22B0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// "0"
extern const char g_00000001417185D8[];   // 0x00000001417185D8

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_140088E90()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 15;
        bLocal = 1;
        aBuffer[0] = 0;
    }
    String_140088E90(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, nLength);
    }
    ~String_140088E90()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

// 0x140AB22B0's body, inlined here with the digit set.
__forceinline unsigned long long FindFirstNotOf_1414EEE60(const StringView_140AB22B0* pView, const char* szSet, unsigned long long nPos)
{
    unsigned long long nCount = *szSet ? strlen(szSet) : 0;
    const char* pData = pView->pData;
    unsigned long long nSize = pView->nSize;
    if (nPos > nSize)
        return (unsigned long long)-1;
    if (nCount == 0)
        return nPos;
    for (; nPos < nSize; ++nPos)
    {
        for (unsigned long long i = 0;; ++i)
        {
            if (i >= nCount)
                return nPos;
            if (pData[nPos] == szSet[i])
                break;
        }
    }
    return (unsigned long long)-1;
}

inline String_140088E90 Rest_1414EEE60(const String_140088E90* pString, unsigned long long nPos)
{
    if (nPos != (unsigned long long)-1)
        return String_140088E90(pString->pData + nPos, pString->nSize - nPos);
    return String_140088E90();
}

// Drops leading zeros (keeping one "0" for zero) and returns whether what is left is all digits.
// 0x00000001414EEE60
bool sub_00000001414EEE60(String_140088E90* pString)
{
    unsigned long long nPos = sub_0000000140AB22B0((const StringView_140AB22B0*)pString, g_00000001417185D8, 0);
    {
        String_140088E90 tRest = Rest_1414EEE60(pString, nPos);
        pString->MoveFrom(tRest);
    }
    if (!pString->nSize)
        sub_0000000140069E00(pString, g_00000001417185D8, 1);
    return FindFirstNotOf_1414EEE60((const StringView_140AB22B0*)pString, "0123456789", 0) == (unsigned long long)-1;
}
