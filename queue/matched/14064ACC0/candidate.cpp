// Looks pKey up in (or adds it to) the table at 0x141A85EC0 with the flag set.
extern char g_0000000141A85EC0[];   // 0x0000000141A85EC0
void* sub_000000014064B670(void* pTable, void* pKey, int nValue, int bFlag);   // 0x000000014064B670

// 0x000000014064ACC0
void* sub_000000014064ACC0(void* pKey, int nValue)
{
    return sub_000000014064B670(g_0000000141A85EC0, pKey, nValue, 1);
}
