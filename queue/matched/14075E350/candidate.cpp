#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_14005CEA0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

struct StringView_14075E350
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        pData[0] = 0;
    }
    String_000000014005D040(const String_000000014005D040& tOther)
    {
        sub_000000014005CDB0((String_1400357E0*)this, tOther.pData, tOther.nSize);
    }
    ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
    void Append(char c)
    {
        unsigned long long nNew = nSize + 1;
        ((String_1400357E0*)((String_14005CEA0*)this))->reserve(nNew);
        char* pText = pData;
        pText[nSize] = c;
        pData[nNew] = 0;
        nSize = nNew;
    }
};

struct Array_14005CE30;
void sub_000000014005CCD0(Array_14005CE30* pArray, unsigned long long nMinimum);   // 0x000000014005CCD0

struct StringArray_14005CB50
{
    String_000000014005D040* pData;             // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    StringArray_14005CB50() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    StringArray_14005CB50(const StringArray_14005CB50&);
    __forceinline void PushBack(const String_000000014005D040& tValue)
    {
        long long nIndex = &tValue - pData;
        if (nCount == nCapacity)
            sub_000000014005CCD0((Array_14005CE30*)this, nCapacity + 1);
        String_000000014005D040* pEnd = pData + nCount;
        if ((unsigned long long)nIndex < nCount)
            new (pEnd) String_000000014005D040(pData[nIndex]);
        else
            new (pEnd) String_000000014005D040(tValue);
        ++nCount;
    }
};

// Splits a text at a separator; empty parts are left out when asked.
// 0x000000014075E350
StringArray_14005CB50 sub_000000014075E350(const StringView_14075E350& tText, char cSeparator, bool bSkipEmpty)
{
    StringArray_14005CB50 tParts;
    String_000000014005D040 tPart;
    for (const char *p = tText.pData, *pEnd = tText.pData + tText.nSize; p != pEnd; ++p)
    {
        char c = *p;
        if (c == cSeparator)
        {
            if (!bSkipEmpty || tPart.nSize)
            {
                tParts.PushBack(tPart);
                tPart.Clear();
            }
        }
        else
            tPart.Append(c);
    }
    if (!bSkipEmpty || tPart.nSize)
        tParts.PushBack(tPart);
    return tParts;
}
