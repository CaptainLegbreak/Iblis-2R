// Releases a short-string-optimised string's heap buffer, if it has one, and leaves it empty.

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

void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

// 0x0000000140752970
void sub_0000000140752970(ShortString* pString)
{
    if (pString->nCapacity >= 16)
    {
        sub_0000000140752EC0(pString->pData, pString->nCapacity + 1);
    }

    pString->nSize = 0;
    pString->nCapacity = 15;
    pString->aBuffer[0] = 0;
}
