// Parses one list field of a TACT config line into the current (last) record: splits the value on whitespace,
// parses each item into a new array through the field's parser and logs a failure. Returns false only for a
// logged error.
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct IAllocator_140AC1700
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

typedef bool (*ParseField_140AC1700)(const char* szValue, unsigned long long nLength, void* pDest);

struct FieldDesc_140AC1700
{
    const char* szName;                     // 0x00
    unsigned long long nElementSize;        // 0x08
    unsigned long long nElementAlign;       // 0x10
    unsigned long long nOffset;             // 0x18
    unsigned long long nCountOffset;        // 0x20
    ParseField_140AC1700 pfnParse;          // 0x28
    char pad30[8];
    unsigned char nFlags;                   // 0x38
    char pad39[3];
    unsigned char nType;                    // 0x3C
    char pad3D[0xB];
};

struct Array_140AC1700
{
    void* pAllocator;                       // 0x00
    void** pData;                           // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};
void sub_0000000140AA1BC0(Array_140AC1700* pArray, unsigned int nMinCapacity);   // 0x0000000140AA1BC0

struct Parser_140AC1700
{
    char pad00[8];
    IAllocator_140AC1700* pAllocator;       // 0x08
    char pad10[0x48];
    unsigned int nLine;                     // 0x58
    char pad5C[0xC];
    unsigned long long* pRecords;           // 0x68
    unsigned int nRecords;                  // 0x70
    char pad74[4];
    Array_140AC1700 arrays;                 // 0x78
};

__forceinline bool IsSpace_140AC1700(char c)
{
    return c == ' ' || (unsigned char)(c - '\t') <= 4;
}

// 0x0000000140AC1700
bool sub_0000000140AC1700(Parser_140AC1700* pParser, char* szValue, unsigned int nLength, const FieldDesc_140AC1700* pField)
{
    char* pStart = szValue;
    unsigned int nCount = 0;
    char* p = szValue;
    while (*p)
    {
        ++nCount;
        while (*p && *p != ' ' && (unsigned char)(*p - '	') > 4)
            ++p;
        while (*p == ' ' || (unsigned char)(*p - '	') <= 4)
            ++p;
    }
    if (!nCount)
        return true;
    void* pData = pParser->pAllocator->Allocate((unsigned long long)nCount * pField->nElementSize, pField->nElementAlign);
    unsigned int i = 0;
    char c = *pStart;
    while (c)
    {
        char* pEnd = pStart;
        while (c && !IsSpace_140AC1700(c))
        {
            ++pEnd;
            c = *pEnd;
        }
        *pEnd = 0;
        if (pEnd > pStart)
        {
            if (!pField->pfnParse(pStart, (unsigned long long)(pEnd - pStart), (char*)pData + i * pField->nElementSize))
            {
                sub_0000000140B57020("tact", 4, "<>", 0, "Failed to parse array field data '%s' for field '%s' (index %u) on line %u",
                                     pStart, pField->szName, i, pParser->nLine);
                pParser->pAllocator->Free(pData);
                return false;
            }
            ++i;
        }
        if (i == nCount)
            break;
        ++pEnd;
        c = *pEnd;
        while (c && IsSpace_140AC1700(c))
        {
            ++pEnd;
            c = *pEnd;
        }
        pStart = pEnd;
    }
    if (pParser->arrays.nSize == pParser->arrays.nCapacity)
        sub_0000000140AA1BC0(&pParser->arrays, pParser->arrays.nSize + 1);
    pParser->arrays.pData[pParser->arrays.nSize] = pData;
    ++pParser->arrays.nSize;
    unsigned long long* pRecord = &pParser->pRecords[pParser->nRecords - 1];
    *(void**)((char*)pRecord + pField->nOffset) = pData;
    *(unsigned int*)((char*)pRecord + pField->nCountOffset) = nCount;
    return true;
}
