// Destroys a range of strings: frees each heap buffer and leaves the string empty in its inline buffer.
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

// 0x00000001412DD530
void sub_00000001412DD530(String_1412DD530* pFirst, String_1412DD530* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nCapacity >= 0x10)
            sub_0000000140752EC0(pFirst->pData, pFirst->nCapacity + 1);
        pFirst->nSize = 0;
        pFirst->nCapacity = 0xF;
        pFirst->aBuffer[0] = 0;
    }
}
