extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* memmove(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

// Appends the text to the string; the text may lie inside the string's own buffer.
// 0x000000014005F130
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength)
{
    String_140035890*& rString = pString;
    unsigned long long nOffset = pText - rString->pData;
    unsigned long long nNewSize = rString->nSize + nLength;
    sub_000000014005CEC0(rString, nNewSize);
    // non-original: a test the compiler removes; it only keeps the original's instruction order
    void* pProbe = rString->pData ? nullptr : rString->pData;
    if (pProbe)
        _ReadWriteBarrier();
    unsigned long long nOldSize = rString->nSize;
    if (nLength)
    {
        if (nOffset < nOldSize)
            memmove(rString->pData + nOldSize, rString->pData + nOffset, nLength);
        else
            memcpy(rString->pData + nOldSize, pText, nLength);
    }
    rString->pData[nNewSize] = '\0';
    rString->nSize = nNewSize;
    return rString;
}
