extern int g_0000000141D67E20;   // 0x0000000141D67E20
extern const char g_0000000141717408[];   // 0x0000000141717408

void* sub_000000014005D350();   // 0x000000014005D350
void AppendTimestamp(void* pLog, const char* szSource, int nLevel, void* pArg, int nArg, const char* szText);   // 0x000000014005D110
void* sub_000000014005D0E0(const char* pszFormat, ...);   // 0x000000014005D0E0

// g_0000000141717408 holds "[%s]: %s\n".
// Writes a log line when its level reaches the current threshold: the stamped entry first, then "[source]: text".
// 0x000000014005E7B0
void sub_000000014005E7B0(const char* szSource, int nLevel, void* pArg, int nArg, const char* szText)
{
    if (nLevel < g_0000000141D67E20)
        return;
    void* pLog = sub_000000014005D350();
    AppendTimestamp(pLog, szSource, nLevel, pArg, nArg, szText);
    sub_000000014005D0E0(g_0000000141717408, szSource, szText);
}
