typedef void* (*sub_0000000140B2C580_Alloc)(unsigned long long nCount, unsigned long long nSize);
typedef char* (*D2StrdupCallback)(const char* pszText);
typedef void (*FreeFunc)(void* pMemory);
extern sub_0000000140B2C580_Alloc g_00000001418A92D8;   // 0x00000001418A92D8
extern D2StrdupCallback gpfn_00000001418A8DF8;   // 0x00000001418A8DF8
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

// Two named endpoints, each with a short and an int (0x48 bytes, zero-filled).
struct Pair_140B140C0
{
    char* pszFirst;                         // 0x00
    short nFirstShort;                      // 0x08
    int nFirst;                             // 0x0C
    char* pszSecond;                        // 0x10
    short nSecondShort;                     // 0x18
    int nSecond;                            // 0x1C
    char pad20[0x28];
};

// Allocates the record and copies both names; on any failure frees what it made and returns null.
// 0x0000000140B140C0
Pair_140B140C0* sub_0000000140B140C0(const char* pszFirst, const char* pszSecond, int nFirst, int nSecond, short nFirstShort, short nSecondShort)
{
    Pair_140B140C0* pPair = (Pair_140B140C0*)g_00000001418A92D8(0x48, 1);
    if (!pPair)
        return nullptr;
    pPair->pszFirst = gpfn_00000001418A8DF8(pszFirst);
    if (pPair->pszFirst)
    {
        pPair->pszSecond = gpfn_00000001418A8DF8(pszSecond);
        if (pPair->pszSecond)
        {
            pPair->nFirstShort = nFirstShort;
            pPair->nSecondShort = nSecondShort;
            pPair->nFirst = nFirst;
            pPair->nSecond = nSecond;
            return pPair;
        }
    }
    gpfn_00000001418A86E8(pPair->pszFirst);
    gpfn_00000001418A86E8(pPair->pszSecond);
    gpfn_00000001418A86E8(pPair);
    return nullptr;
}
