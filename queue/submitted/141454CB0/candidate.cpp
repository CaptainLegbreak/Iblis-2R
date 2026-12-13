// Releases both short-string-optimised strings of the pair, second first, leaving them empty.

struct ShortString
{
    union
    {
        char* pData;            // 0x00 when the capacity is 16 or more
        char aBuffer[16];       // 0x00 otherwise
    };
    unsigned long long nSize;       // 0x10
    unsigned long long nCapacity;   // 0x18
};

struct StringPair_141454CB0
{
    ShortString tFirst;             // 0x00
    ShortString tSecond;            // 0x20
};

void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

inline void Tidy(ShortString* pString)
{
    if (pString->nCapacity >= 16)
        sub_00000001407C3A90(pString->pData, pString->nCapacity + 1);
    pString->nSize = 0;
    pString->nCapacity = 15;
    pString->aBuffer[0] = 0;
}

// 0x0000000141454CB0
void sub_0000000141454CB0(StringPair_141454CB0* pPair)
{
    Tidy(&pPair->tSecond);
    Tidy(&pPair->tFirst);
}
