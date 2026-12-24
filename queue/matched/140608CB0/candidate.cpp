struct UI
{
    char pad0[0xB9];
    bool bEnabled;   // 0xB9
};

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;                 // 0x0000000141DEF328

struct List_140608CB0
{
    char pad0[0x560];
    unsigned long long nCount;   // 0x560
};

// 0x0000000140608CB0
bool sub_0000000140608CB0(List_140608CB0* pList, int nIndex)
{
    if (nIndex < 0 || (unsigned long long)nIndex >= pList->nCount)
        return false;

    bool bEnabled;
    if (g_0000000141E076A8)
        bEnabled = g_0000000141E076A8->bEnabled;
    else
        bEnabled = g_0000000141DEF328 > 0.0f;

    if (!bEnabled)
        return false;
    return pList->nCount != 0;
}
