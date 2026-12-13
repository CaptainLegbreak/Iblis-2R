// Destroys a range of strings: frees each heap buffer and leaves the string empty in its inline buffer.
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

// 0x000000014136BD90
void sub_000000014136BD90(String_14136BD90* pFirst, String_14136BD90* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nCapacity >= 0x10)
            sub_00000001407C3A90(pFirst->pData, pFirst->nCapacity + 1);
        pFirst->nSize = 0;
        pFirst->nCapacity = 0xF;
        pFirst->aBuffer[0] = 0;
    }
}
