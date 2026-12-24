// Looks pKey up in (or adds it to) the table at 0x141996CC0 with the flag set.
extern char g_0000000141996CC0[];   // 0x0000000141996CC0
void* sub_00000001405DBEC0(void* pTable, void* pKey, int nValue, int bFlag);   // 0x00000001405DBEC0

// 0x00000001405DB510
void* sub_00000001405DB510(void* pKey, int nValue)
{
    return sub_00000001405DBEC0(g_0000000141996CC0, pKey, nValue, 1);
}
