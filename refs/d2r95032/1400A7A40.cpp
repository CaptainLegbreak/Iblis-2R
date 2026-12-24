struct UI
{
    unsigned char reserved[0xDA];
    bool bDirty;    // 0xDA
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern bool g_0000000141D6826E;   // 0x0000000141D6826E
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

bool sub_00000001400BD230(bool bFlag);   // 0x00000001400BD230
bool sub_0000000140656CC0(int nMethod);   // 0x0000000140656CC0

// Stores the option, then refreshes either directly or by marking the interface.
// 0x00000001400A7A40
void sub_00000001400A7A40(void* pContext, const int* pValue)
{
    g_0000000141D6826E = *pValue != 0;
    if (!sub_00000001400BD230(true))
        return;
    if (!g_0000000141D6826E && !g_0000000141EBE4B7)
    {
        sub_0000000140656CC0(1);
        return;
    }
    if (g_0000000141EF6910)
        g_0000000141EF6910->bDirty = true;
}
