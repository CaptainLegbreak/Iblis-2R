#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_14005CEC0;
struct String_140035890
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEC0
};

struct StringView_1407CF290
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D060()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        pData[0] = 0;
    }
    String_000000014005D060(const String_000000014005D060& tOther)
    {
        sub_000000014005CDA0((String_140035890*)this, tOther.pData, tOther.nSize);
    }
    ~String_000000014005D060()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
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
        ((String_140035890*)((String_14005CEC0*)this))->reserve(nNew);
        char* pText = pData;
        pText[nSize] = c;
        pData[nNew] = 0;
        nSize = nNew;
    }
};

struct Array_14005CE20;
void sub_000000014005CCC0(Array_14005CE20* pArray, unsigned long long nMinimum);   // 0x000000014005CCC0

struct StringArray_14005CB40
{
    String_000000014005D060* pData;             // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    StringArray_14005CB40() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    StringArray_14005CB40(const StringArray_14005CB40&);
    __forceinline void PushBack(const String_000000014005D060& tValue)
    {
        long long nIndex = &tValue - pData;
        if (nCount == nCapacity)
            sub_000000014005CCC0((Array_14005CE20*)this, nCapacity + 1);
        String_000000014005D060* pEnd = pData + nCount;
        if ((unsigned long long)nIndex < nCount)
            new (pEnd) String_000000014005D060(pData[nIndex]);
        else
            new (pEnd) String_000000014005D060(tValue);
        ++nCount;
    }
};

// Splits a text at a separator; empty parts are left out when asked.
// 0x00000001407CF290
StringArray_14005CB40 sub_00000001407CF290(const StringView_1407CF290& tText, char cSeparator, bool bSkipEmpty)
{
    StringArray_14005CB40 tParts;
    String_000000014005D060 tPart;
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
