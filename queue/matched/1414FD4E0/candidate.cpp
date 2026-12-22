struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
// Finds pNeedle (nNeedleSize bytes) in pText (nTextSize bytes) at or after nStart; returns its offset or -1.
// 0x000000014005F220
static __declspec(noinline) unsigned long long sub_000000014005F220(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize)
{
    if (nStart > nTextSize)
        return (unsigned long long)-1;
    if (nNeedleSize == 0)
        return nStart;
    for (; nStart + nNeedleSize <= nTextSize; ++nStart)
    {
        const char* pCandidate = pText + nStart;
        for (unsigned long long i = 0; ; ++i)
        {
            if (i >= nNeedleSize)
                return nStart;
            if (pCandidate[i] != pNeedle[i])
                break;
        }
    }
    return (unsigned long long)-1;
}

struct TextView_1414FD4E0
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08

    TextView_1414FD4E0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
    unsigned long long Find(const TextView_1414FD4E0& tNeedle, unsigned long long nStart) const
    {
        return sub_000000014005F220(pData, nSize, tNeedle.pData, nStart, tNeedle.nSize);
    }
    TextView_1414FD4E0 SubStr(unsigned long long nStart, unsigned long long nCount) const
    {
        return TextView_1414FD4E0(pData + nStart, nCount < nSize - nStart ? nCount : nSize - nStart);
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
    String_000000014005D060(TextView_1414FD4E0 tText)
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

struct StringArray_14005CB40
{
    String_000000014005D060* pData;             // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    StringArray_14005CB40() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    StringArray_14005CB40(const StringArray_14005CB40& t);
    __forceinline void PushBack(String_000000014005D060&& tValue);
};

struct Array_14005CE20;
void sub_000000014005CCC0(Array_14005CE20* pArray, unsigned long long nMinimum);   // 0x000000014005CCC0

// 0x000000014005CB40, inlined.
void StringArray_14005CB40::PushBack(String_000000014005D060&& tValue)
{
    long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        sub_000000014005CCC0((Array_14005CE20*)this, nCapacity + 1);
    String_000000014005D060* pEnd = pData + nCount;
    String_000000014005D060* pSource = (unsigned long long)nIndex < nCount ? pData + nIndex : &tValue;
    pEnd->String_000000014005D060::String_000000014005D060(static_cast<String_000000014005D060&&>(*pSource));
    ++nCount;
}

// Splits a text at every occurrence of a separator and returns the pieces, empty ones included.
// 0x00000001414FD4E0
StringArray_14005CB40 sub_00000001414FD4E0(const TextView_1414FD4E0& tText, const TextView_1414FD4E0& tSeparator)
{
    StringArray_14005CB40 tPieces;
    unsigned long long nStart = 0;
    unsigned long long nEnd = tText.Find(tSeparator, nStart);
    while (nEnd != (unsigned long long)-1)
    {
        tPieces.PushBack(String_000000014005D060(tText.SubStr(nStart, nEnd - nStart)));
        nStart = nEnd + tSeparator.nSize;
        nEnd = tText.Find(tSeparator, nStart);
    }
    tPieces.PushBack(String_000000014005D060(tText.SubStr(nStart, (unsigned long long)-1)));
    return tPieces;
}
