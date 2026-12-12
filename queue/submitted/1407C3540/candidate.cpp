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

void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

// 0x00000001407C3540
void sub_00000001407C3540(ShortString* pString)
{
    if (pString->nCapacity >= 16)
    {
        sub_00000001407C3A90(pString->pData, pString->nCapacity + 1);
    }

    pString->nSize = 0;
    pString->nCapacity = 15;
    pString->aBuffer[0] = 0;
}
