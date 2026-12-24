extern int g_0000000141C78C0F;   // 0x0000000141C78C0F

void* sub_000000014005D330();   // 0x000000014005D330
void AppendTimestamp(void* pLog, const char* szSource, int nLevel, void* pArg, int nArg, const char* szText);   // 0x000000014005D0F0
void* sub_000000014005D0C0(const char* pszFormat, ...);   // 0x000000014005D0C0

// g_000000014162B6C8 holds "[%s]: %s\n".
// Writes a log line when its level reaches the current threshold: the stamped entry first, then "[source]: text".
// 0x000000014005E6B0
void sub_000000014005E6B0(const char* szSource, int nLevel, void* pArg, int nArg, const char* szText)
{
    if (nLevel < g_0000000141C78C0F)
        return;
    void* pLog = sub_000000014005D330();
    AppendTimestamp(pLog, szSource, nLevel, pArg, nArg, szText);
    sub_000000014005D0C0("[%s]: %s\n", szSource, szText);
}
