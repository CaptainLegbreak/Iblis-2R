// Constructs an empty short string: data -> inline buffer, size 0, capacity 15 with the inline flag.
struct sub_00000001412884D0Strc
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];
};

// 0x00000001412884D0
sub_00000001412884D0Strc* sub_00000001412884D0(void* pThis, sub_00000001412884D0Strc* pString)
{
    pString->pData = pString->szBuffer;
    pString->nSize = 0;
    pString->nCapacity = 0x800000000000000fULL;
    pString->pData[0] = 0;
    return pString;
}
