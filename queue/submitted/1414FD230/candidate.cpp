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

struct StringView_1414FD230
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08

    StringView_1414FD230 Sub(unsigned long long nFrom, unsigned long long n) const
    {
        StringView_1414FD230 t;
        t.nSize = n < nSize - nFrom ? n : nSize - nFrom;
        t.pData = pData + nFrom;
        return t;
    }
    __forceinline unsigned long long FindFirstOf(const StringView_1414FD230& tSet, unsigned long long nPos) const
    {
        if (nPos > nSize)
            return (unsigned long long)-1;
        if (tSet.nSize == 0)
            return nPos;
        for (unsigned long long i = nPos; i < nSize; ++i)
            for (unsigned long long j = 0; j < tSet.nSize; ++j)
                if (pData[i] == tSet.pData[j])
                    return i;
        return (unsigned long long)-1;
    }
};

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // 0x000000014005D060
    String_000000014005D060(String_000000014005D060&& other);
    String_000000014005D060(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, nLength);
    }
    String_000000014005D060(const StringView_1414FD230& tText)
    {
        sub_000000014005CDA0((String_140035890*)this, tText.pData, tText.nSize);
    }
    ~String_000000014005D060()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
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
    __forceinline void PushBack(String_000000014005D060&& tValue)
    {
        long long nIndex = &tValue - pData;
        if (nCount == nCapacity)
            sub_000000014005CCC0((Array_14005CE20*)this, nCapacity + 1);
        String_000000014005D060* pEnd = pData + nCount;
        String_000000014005D060* pSource = (unsigned long long)nIndex < nCount ? pData + nIndex : &tValue;
        pEnd->String_000000014005D060::String_000000014005D060(static_cast<String_000000014005D060&&>(*pSource));
        ++nCount;
    }
};

// Splits a text at every character of the set.
// 0x00000001414FD230
StringArray_14005CB40 sub_00000001414FD230(const StringView_1414FD230& tText, const StringView_1414FD230& tSeparators)
{
    StringArray_14005CB40 tParts;
    unsigned long long nStart = 0;
    unsigned long long nPos = tText.FindFirstOf(tSeparators, 0);
    while (nPos != (unsigned long long)-1)
    {
        tParts.PushBack(String_000000014005D060(tText.Sub(nStart, nPos - nStart)));
        nStart = nPos + 1;
        nPos = tText.FindFirstOf(tSeparators, nStart);
    }
    tParts.PushBack(String_000000014005D060(tText.pData + nStart, tText.nSize - nStart));
    return tParts;
}
