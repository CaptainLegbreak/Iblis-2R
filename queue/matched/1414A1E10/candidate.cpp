void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

struct String_1412DD530
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;   // 0x10
    unsigned long long nCapacity;   // 0x18
};

void sub_00000001412DD530(String_1412DD530* pFirst, String_1412DD530* pLast);   // 0x00000001412DD530

inline void TidyString(String_1412DD530* pString)
{
    if (pString->nCapacity >= 0x10)
        sub_0000000140752EC0(pString->pData, pString->nCapacity + 1);
    pString->nSize = 0;
    pString->nCapacity = 0xF;
    pString->aBuffer[0] = 0;
}

struct Object_1414A1E10
{
    String_1412DD530* pFirst;   // 0x00
    String_1412DD530* pLast;    // 0x08
    String_1412DD530* pEnd;     // 0x10
    char aUnk18[0x8];           // 0x18
    String_1412DD530 tName;     // 0x20
    char aUnk40[0x8];           // 0x40
    String_1412DD530 tValue;    // 0x48
};

// Destructor: frees both strings, then the vector of strings.
// 0x00000001414A1E10
void sub_00000001414A1E10(Object_1414A1E10* pThis)
{
    TidyString(&pThis->tValue);
    TidyString(&pThis->tName);
    if (pThis->pFirst)
    {
        sub_00000001412DD530(pThis->pFirst, pThis->pLast);
        sub_0000000140752EC0(pThis->pFirst, (unsigned long long)((char*)pThis->pEnd - (char*)pThis->pFirst) & ~0x1Full);
        pThis->pFirst = nullptr;
        pThis->pLast = nullptr;
        pThis->pEnd = nullptr;
    }
}
