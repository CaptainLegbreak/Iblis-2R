struct Source_140AEA950
{
    char pad00[0x50];               // 0x00
    int nVersion;                   // 0x50
};

class Iterator_140AEA950
{
public:
    char pad00[0x78];               // 0x00
    Source_140AEA950* pSource;      // 0x78
    int nVersion;                   // 0x80
    char pad84[0xC];                // 0x84
    int nCount;                     // 0x90
    void** ppItems;                 // 0x98
    char padA0[0x10];               // 0xA0
    int nNext;                      // 0xB0

    void* sub_0000000140AEA950(int* pError);
};

// Returns the next item, or null at the end; a changed source sets error 25.
// 0x0000000140AEA950
void* Iterator_140AEA950::sub_0000000140AEA950(int* pError)
{
    if (*pError > 0)
        return nullptr;
    if (nVersion != pSource->nVersion)
    {
        *pError = 0x19;
        return nullptr;
    }
    const int nIndex = nNext;
    if (nIndex >= nCount)
        return nullptr;
    nNext = nIndex + 1;
    if (nIndex < 0)
        return nullptr;
    return ppItems[nIndex];
}
