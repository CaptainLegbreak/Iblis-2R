struct Settings_1406786B0
{
    char pad0[0xB9];
    bool bEnabled;   // 0xB9
};

extern Settings_1406786B0* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;                 // 0x0000000141EDE590

struct List_1406786B0
{
    char pad0[0x560];
    unsigned long long nCount;   // 0x560
};

// 0x00000001406786B0
bool sub_00000001406786B0(List_1406786B0* pList, int nIndex)
{
    if (nIndex < 0 || (unsigned long long)nIndex >= pList->nCount)
        return false;

    bool bEnabled;
    if (g_0000000141EF6910)
        bEnabled = g_0000000141EF6910->bEnabled;
    else
        bEnabled = g_0000000141EDE590 > 0.0f;

    if (!bEnabled)
        return false;
    return pList->nCount != 0;
}
