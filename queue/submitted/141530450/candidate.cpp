void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

struct String_14136BD90
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;   // 0x10
    unsigned long long nCapacity;   // 0x18
};

void sub_000000014136BD90(String_14136BD90* pFirst, String_14136BD90* pLast);   // 0x000000014136BD90

inline void TidyString(String_14136BD90* pString)
{
    if (pString->nCapacity >= 0x10)
        sub_00000001407C3A90(pString->pData, pString->nCapacity + 1);
    pString->nSize = 0;
    pString->nCapacity = 0xF;
    pString->aBuffer[0] = 0;
}

struct Object_141530450
{
    String_14136BD90* pFirst;   // 0x00
    String_14136BD90* pLast;    // 0x08
    String_14136BD90* pEnd;     // 0x10
    char aUnk18[0x8];           // 0x18
    String_14136BD90 tName;     // 0x20
    char aUnk40[0x8];           // 0x40
    String_14136BD90 tValue;    // 0x48
};

// Destructor: frees both strings, then the vector of strings.
// 0x0000000141530450
void sub_0000000141530450(Object_141530450* pThis)
{
    TidyString(&pThis->tValue);
    TidyString(&pThis->tName);
    if (pThis->pFirst)
    {
        sub_000000014136BD90(pThis->pFirst, pThis->pLast);
        sub_00000001407C3A90(pThis->pFirst, (unsigned long long)((char*)pThis->pEnd - (char*)pThis->pFirst) & ~0x1Full);
        pThis->pFirst = nullptr;
        pThis->pLast = nullptr;
        pThis->pEnd = nullptr;
    }
}
