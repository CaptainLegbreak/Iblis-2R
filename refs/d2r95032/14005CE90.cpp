// Sets a string up empty, on its 16 bytes of inline storage (capacity 15, marked as inline).
struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];
};

// 0x000000014005CE90
void sub_000000014005CE90(InlineString16* pString)
{
    pString->pData = pString->aInline;
    pString->nSize = 0;
    pString->nCapacity = 15 | 0x8000000000000000ull;
    pString->pData[0] = 0;
}
