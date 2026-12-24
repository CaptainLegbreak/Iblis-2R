// Destroys a record holding a string and a vector of strings: frees the vector's strings and buffer, then the string.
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

struct sub_0000000141440DF0Strc
{
    String_1412DD530 szName;   // 0x00
    String_1412DD530* pFirst;   // 0x20
    String_1412DD530* pLast;   // 0x28
    String_1412DD530* pEnd;   // 0x30
};

// 0x0000000141440DF0
void sub_0000000141440DF0(sub_0000000141440DF0Strc* pRecord)
{
    if (pRecord->pFirst)
    {
        sub_00000001412DD530(pRecord->pFirst, pRecord->pLast);
        sub_0000000140752EC0(pRecord->pFirst, (pRecord->pEnd - pRecord->pFirst) * sizeof(String_1412DD530));
        pRecord->pFirst = nullptr;
        pRecord->pLast = nullptr;
        pRecord->pEnd = nullptr;
    }
    if (pRecord->szName.nCapacity >= 0x10)
        sub_0000000140752EC0(pRecord->szName.pData, pRecord->szName.nCapacity + 1);
    pRecord->szName.nSize = 0;
    pRecord->szName.nCapacity = 0xF;
    pRecord->szName.aBuffer[0] = 0;
}
