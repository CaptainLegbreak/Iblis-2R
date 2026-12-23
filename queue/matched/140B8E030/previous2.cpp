typedef void* (*sub_0000000140BA64F0_Alloc)(unsigned long long nCount, unsigned long long nSize);
typedef char* (*DupFunc_140B8E030)(const char* pszText);
typedef void (*FreeFunc)(void* pMemory);
extern sub_0000000140BA64F0_Alloc g_0000000141997AF8;   // 0x0000000141997AF8
extern DupFunc_140B8E030 gpfn_0000000141997938;   // 0x0000000141997938
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

// Two named endpoints, each with a short and an int (0x48 bytes, zero-filled).
struct Pair_140B8E030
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
// 0x0000000140B8E030
Pair_140B8E030* sub_0000000140B8E030(const char* pszFirst, const char* pszSecond, int nFirst, int nSecond, short nFirstShort, short nSecondShort)
{
    Pair_140B8E030* pPair = (Pair_140B8E030*)g_0000000141997AF8(0x48, 1);
    if (!pPair)
        return nullptr;
    pPair->pszFirst = gpfn_0000000141997938(pszFirst);
    if (pPair->pszFirst)
    {
        pPair->pszSecond = gpfn_0000000141997938(pszSecond);
        if (pPair->pszSecond)
        {
            pPair->nFirstShort = nFirstShort;
            pPair->nSecondShort = nSecondShort;
            pPair->nFirst = nFirst;
            pPair->nSecond = nSecond;
            return pPair;
        }
    }
    gpfn_0000000141997548(pPair->pszFirst);
    gpfn_0000000141997548(pPair->pszSecond);
    gpfn_0000000141997548(pPair);
    return nullptr;
}
