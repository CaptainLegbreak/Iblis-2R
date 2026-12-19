#include <string.h>
#pragma intrinsic(memcpy, memcmp, strlen)

struct String_140035890;
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nRequired);   // 0x000000014005CEC0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 255-character buffer of its own; the capacity's top bit marks that buffer.
struct Name_1407C9B70
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x100];            // 0x18

    Name_1407C9B70(const char* pText)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
        unsigned long long nLength = 0;
        if (*pText)
        {
            nLength = strlen(pText);
            nCapacity = 0x80000000000000FFULL;
            sub_000000014005CEC0((String_140035890*)this, nLength);
            if (nLength)
                memcpy(pData, pText, nLength);
        }
        else
        {
            nCapacity = 0x80000000000000FFULL;
            sub_000000014005CEC0((String_140035890*)this, 0);
        }
        pData[nLength] = 0;
        nSize = nLength;
    }

    Name_1407C9B70(const char* pText, unsigned long long nLength)
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x80000000000000FFULL;
        aBuffer[0] = 0;
        sub_000000014005CEC0((String_140035890*)this, nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }

    ~Name_1407C9B70()
    {
        if (!(nCapacity & 0x8000000000000000ULL))
            sub_0000000140BB4BD0()->Free(pData);
    }
};

static __forceinline int Compare_1407C9B70(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCount = nRight >= nLeft ? nLeft : nRight;
    if (nCount)
    {
        int nResult = memcmp(pLeft, pRight, nCount);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}

// Upper-cases the letters; false when the name holds a character other than letters, digits, '-', '_' (stops at '.').
static __forceinline bool MakeUpper_1407C9B70(char* pText, unsigned long long nLength)
{
    bool bResult = true;
    for (char* p = pText; p != pText + nLength; ++p)
    {
        char c = *p;
        if ((unsigned char)(c - 'a') <= 25 || (unsigned char)(c - 'A') <= 25)
        {
            *p = (unsigned char)(c - 'a') <= 25 ? (char)(c - 0x20) : c;
        }
        else if (!((unsigned char)(c - '0') <= 9 || c == '-' || c == '_'))
        {
            if (c != '.')
                bResult = false;
            break;
        }
    }
    return bResult;
}

struct Entry_1407C9B70
{
    char pad00[0x20];
    char* pName;                    // 0x20
    unsigned long long nNameLength; // 0x28
};

struct Owner_1407C9B70
{
    char pad000[0x360];
    Entry_1407C9B70** ppEntries;    // 0x360
    unsigned long long nEntries;    // 0x368
};

// 0x00000001407C9B70
Entry_1407C9B70* sub_00000001407C9B70(Owner_1407C9B70* pOwner, const char* pName, bool bIgnoreCase)
{
    Name_1407C9B70 search(pName);
    bool bValid = true;
    if (bIgnoreCase)
        bValid = MakeUpper_1407C9B70(search.pData, search.nSize);

    Entry_1407C9B70** ppEnd = pOwner->ppEntries + pOwner->nEntries;
    for (Entry_1407C9B70** pp = pOwner->ppEntries; pp != ppEnd; ++pp)
    {
        Entry_1407C9B70* pEntry = *pp;
        if (bIgnoreCase && bValid)
        {
            Name_1407C9B70 entry(pEntry->pName, pEntry->nNameLength);
            MakeUpper_1407C9B70(entry.pData, entry.nSize);
            if (Compare_1407C9B70(entry.pData, entry.nSize, search.pData, search.nSize) == 0)
                return pEntry;
        }
        else if (Compare_1407C9B70(pEntry->pName, pEntry->nNameLength, pName, strlen(pName)) == 0)
        {
            return pEntry;
        }
    }
    return nullptr;
}
