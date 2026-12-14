extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)

extern void* g_0000000141748270[];   // 0x0000000141748270

struct Name_1406DC600
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szInline[0xA0];                    // 0x18
};
struct Path_1406DC600
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szInline[0x08];                    // 0x18
};
struct Object_1406DC600
{
    void** pVtbl;                           // 0x00
    void* aUnk08[13];                       // 0x08
    int nMask;                              // 0x68
    Name_1406DC600 tName;                   // 0x70
    short nShort;                           // 0x128
    Path_1406DC600 tPath;                   // 0x130
};
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

// Constructor: clears the members, sets the mask to 0xFFFFF, starts both strings empty in their inline buffers and
// assigns the name when one is given.
// 0x00000001406DC600
Object_1406DC600* sub_00000001406DC600(Object_1406DC600* pThis, const char* szName)
{
    pThis->nMask = 0xFFFFF;
    pThis->aUnk08[0] = nullptr;
    pThis->aUnk08[1] = nullptr;
    pThis->pVtbl = g_0000000141748270;
    for (int i = 2; i < 13; ++i)
        pThis->aUnk08[i] = nullptr;
    pThis->tName.pData = pThis->tName.szInline;
    pThis->tName.nSize = 0;
    pThis->tName.pData[0] = '\0';
    pThis->tName.nCapacity = 0x800000000000009Aull;
    pThis->tPath.pData = pThis->tPath.szInline;
    pThis->tPath.nCapacity = 0x8000000000000001ull;
    pThis->nShort = 0;
    pThis->tPath.nSize = 0;
    if (*szName)
        sub_0000000140069E00(&pThis->tName, szName, strlen(szName));
    return pThis;
}
