typedef unsigned long long U64;
U64 sub_0000000140B54150(const char* text, U64 length, unsigned int* out, bool* error);   // 0x0000000140B54150
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);           // 0x0000000140B57020

struct Sizes_140AD5540
{
    char pad00[0x10];
    unsigned int nCSize;                // 0x10
    char pad14[0x24 - 0x14];
    unsigned int nESize;                // 0x24
};

__forceinline bool IsSpace_140AD5540(char c)
{
    return c == ' ' || static_cast<unsigned char>(c - 9) <= 4;
}

__forceinline bool ParseSize_140AD5540(const char** ppCursor, const char* pEnd, unsigned int* pValue)
{
    for (const char* p = *ppCursor; p < pEnd && IsSpace_140AD5540(*p);)
        *ppCursor = ++p;
    if (*ppCursor >= pEnd)
        return false;
    bool bError = false;
    U64 n = sub_0000000140B54150(*ppCursor, pEnd - *ppCursor, pValue, &bError);
    if (bError)
        return false;
    *ppCursor += n;
    return true;
}

__forceinline bool ParseSizeA_140AD5540(const char** ppCursor, const char* pEnd, unsigned int* pValue)
{
    while (*ppCursor < pEnd && IsSpace_140AD5540(**ppCursor))
        ++*ppCursor;
    if (*ppCursor >= pEnd)
        return false;
    bool bError = false;
    U64 n = sub_0000000140B54150(*ppCursor, pEnd - *ppCursor, pValue, &bError);
    if (bError)
        return false;
    *ppCursor += n;
    return true;
}

__forceinline bool ParseSizeB_140AD5540(const char** ppCursor, const char* pEnd, unsigned int* pValue)
{
    for (const char* p = *ppCursor; p < pEnd && IsSpace_140AD5540(*p);)
        *ppCursor = ++p;
    if (*ppCursor >= pEnd)
        return false;
    bool bError = false;
    U64 n = sub_0000000140B54150(*ppCursor, pEnd - *ppCursor, pValue, &bError);
    if (bError)
        return false;
    *ppCursor += n;
    return true;
}

// 0x0000000140AD5540
bool sub_0000000140AD5540(const char* szKey, const char** ppCursor, const char* pEnd, Sizes_140AD5540* pSizes)
{
    if (!ParseSize_140AD5540(ppCursor, pEnd, &pSizes->nCSize))
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Invalid build config. Missing or invalid C-Size value for manfiest key '%s'.", szKey);
        return false;
    }
    if (!ParseSize_140AD5540(ppCursor, pEnd, &pSizes->nESize))
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Invalid build config. Missing or invalid E-Size value for manfiest key '%s'.", szKey);
        return false;
    }
    return true;
}

