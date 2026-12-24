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

struct StringView_14146EC00
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08

    StringView_14146EC00 Sub(unsigned long long nFrom, unsigned long long n) const
    {
        StringView_14146EC00 t;
        t.nSize = n < nSize - nFrom ? n : nSize - nFrom;
        t.pData = pData + nFrom;
        return t;
    }
    __forceinline unsigned long long FindFirstOf(const StringView_14146EC00& tSet, unsigned long long nPos) const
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

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // 0x000000014005D040
    String_000000014005D040(String_000000014005D040&& other);
    String_000000014005D040(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0((String_1400357E0*)this, pText, nLength);
    }
    String_000000014005D040(const StringView_14146EC00& tText)
    {
        sub_000000014005CDB0((String_1400357E0*)this, tText.pData, tText.nSize);
    }
    ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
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
    __forceinline void PushBack(String_000000014005D040&& tValue)
    {
        long long nIndex = &tValue - pData;
        if (nCount == nCapacity)
            sub_000000014005CCD0((Array_14005CE30*)this, nCapacity + 1);
        String_000000014005D040* pEnd = pData + nCount;
        String_000000014005D040* pSource = (unsigned long long)nIndex < nCount ? pData + nIndex : &tValue;
        pEnd->String_000000014005D040::String_000000014005D040(static_cast<String_000000014005D040&&>(*pSource));
        ++nCount;
    }
};

// Splits a text at every character of the set.
// 0x000000014146EC00
StringArray_14005CB50 sub_000000014146EC00(const StringView_14146EC00& tText, const StringView_14146EC00& tSeparators)
{
    StringArray_14005CB50 tParts;
    unsigned long long nStart = 0;
    unsigned long long nPos = tText.FindFirstOf(tSeparators, 0);
    while (nPos != (unsigned long long)-1)
    {
        tParts.PushBack(String_000000014005D040(tText.Sub(nStart, nPos - nStart)));
        nStart = nPos + 1;
        nPos = tText.FindFirstOf(tSeparators, nStart);
    }
    tParts.PushBack(String_000000014005D040(tText.pData + nStart, tText.nSize - nStart));
    return tParts;
}
