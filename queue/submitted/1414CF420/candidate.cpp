// Destroys a record holding a string and a vector of strings: frees the vector's strings and buffer, then the string.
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

void sub_000000014136BD90(String_14136BD90* pFirst, String_14136BD90* pLast);   // 0x000000014136BD90

struct sub_00000001414CF420Strc
{
    String_14136BD90 szName;   // 0x00
    String_14136BD90* pFirst;   // 0x20
    String_14136BD90* pLast;   // 0x28
    String_14136BD90* pEnd;   // 0x30
};

// 0x00000001414CF420
void sub_00000001414CF420(sub_00000001414CF420Strc* pRecord)
{
    if (pRecord->pFirst)
    {
        sub_000000014136BD90(pRecord->pFirst, pRecord->pLast);
        sub_00000001407C3A90(pRecord->pFirst, (pRecord->pEnd - pRecord->pFirst) * sizeof(String_14136BD90));
        pRecord->pFirst = nullptr;
        pRecord->pLast = nullptr;
        pRecord->pEnd = nullptr;
    }
    if (pRecord->szName.nCapacity >= 0x10)
        sub_00000001407C3A90(pRecord->szName.pData, pRecord->szName.nCapacity + 1);
    pRecord->szName.nSize = 0;
    pRecord->szName.nCapacity = 0xF;
    pRecord->szName.aBuffer[0] = 0;
}
