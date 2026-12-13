// Constructs an empty short string: data -> inline buffer, size 0, capacity 15 with the inline flag.
struct sub_000000014130EAC0Strc
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];
};

// 0x000000014130EAC0
sub_000000014130EAC0Strc* sub_000000014130EAC0(void* pThis, sub_000000014130EAC0Strc* pString)
{
    pString->pData = pString->szBuffer;
    pString->nSize = 0;
    pString->nCapacity = 0x800000000000000fULL;
    pString->pData[0] = 0;
    return pString;
}
