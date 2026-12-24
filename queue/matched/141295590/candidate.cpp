struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
// Finds pNeedle (nNeedleSize bytes) in pText (nTextSize bytes) at or after nStart; returns its offset or -1.
// 0x000000014005F000
static __declspec(noinline) unsigned long long sub_000000014005F000(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize)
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

struct TextView_141295590
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08

    TextView_141295590(const char* p, unsigned long long n) : pData(p), nSize(n) {}
    unsigned long long Find(const TextView_141295590& tNeedle, unsigned long long nStart) const
    {
        return sub_000000014005F000(pData, nSize, tNeedle.pData, nStart, tNeedle.nSize);
    }
    TextView_141295590 SubStr(unsigned long long nStart, unsigned long long nCount) const
    {
        return TextView_141295590(pData + nStart, nCount < nSize - nStart ? nCount : nSize - nStart);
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
    String_000000014005D040(TextView_141295590 tText)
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

struct StringArray_14005CB50
{
    String_000000014005D040* pData;             // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void PushBack(String_000000014005D040&& tValue);
};

struct Array_14005CE30;
void sub_000000014005CCD0(Array_14005CE30* pArray, unsigned long long nMinimum);   // 0x000000014005CCD0

// 0x000000014005CB50, inlined.
void StringArray_14005CB50::PushBack(String_000000014005D040&& tValue)
{
    long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        sub_000000014005CCD0((Array_14005CE30*)this, nCapacity + 1);
    String_000000014005D040* pEnd = pData + nCount;
    String_000000014005D040* pSource = (unsigned long long)nIndex < nCount ? pData + nIndex : &tValue;
    pEnd->String_000000014005D040::String_000000014005D040(static_cast<String_000000014005D040&&>(*pSource));
    ++nCount;
}

// Splits a text at every occurrence of a separator and appends the pieces, empty ones included, to the array.
// 0x0000000141295590
void sub_0000000141295590(const TextView_141295590& tText, StringArray_14005CB50* pPieces, const TextView_141295590& tSeparator)
{
    unsigned long long nStart = 0;
    unsigned long long nEnd = tText.Find(tSeparator, nStart);
    while (nEnd != (unsigned long long)-1)
    {
        pPieces->PushBack(String_000000014005D040(tText.SubStr(nStart, nEnd - nStart)));
        nStart = nEnd + tSeparator.nSize;
        nEnd = tText.Find(tSeparator, nStart);
    }
    pPieces->PushBack(String_000000014005D040(tText.SubStr(nStart, (unsigned long long)-1)));
}
