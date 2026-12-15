// 0x00000001408DC920  appends a default-constructed 0xD0-byte entry to an array, growing it first when full

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Entry_1408DC920
{
    char szName[0x28];                  // 0x00
    unsigned long long nValue28;        // 0x28
    unsigned long long nValue30;        // 0x30
    bool bFlag38;                       // 0x38
    char aPad39[7];
    int nValue40;                       // 0x40
    char aPad44[0x58 - 0x44];
    char aBlock58[0x60];                // 0x58
    int nValueB8;                       // 0xB8
    int nPadBC;
    unsigned long long nMaskC0;         // 0xC0
    unsigned long long nValueC8;        // 0xC8
};

struct Array_1408DC920
{
    Entry_1408DC920* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;
};

void sub_000000014088ABB0(Array_1408DC920* pArray, unsigned long long nRequired);   // 0x000000014088ABB0


// 0x00000001408DC920
void sub_00000001408DC920(Array_1408DC920* pArray)
{
    if (pArray->nCount == pArray->nCapacity)
        sub_000000014088ABB0(pArray, pArray->nCapacity + 1);
    Entry_1408DC920& rEntry = pArray->pData[pArray->nCount];
    rEntry.szName[0] = 0;
    rEntry.nValue28 = 0;
    rEntry.nValue30 = 0;
    rEntry.bFlag38 = false;
    rEntry.nValue40 = 0;
    memset(rEntry.aBlock58, 0, sizeof(rEntry.aBlock58));
    rEntry.nValueB8 = 0;
    rEntry.nMaskC0 = 0xFFFFF;
    rEntry.nValueC8 = 0;
    ++pArray->nCount;
}
