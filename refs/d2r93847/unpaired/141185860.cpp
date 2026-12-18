// Formats a StatsD gauge line ("<name>:<value>|g") into the buffer; returns the formatter's result.

int sub_0000000140139CD0(char* szDest, unsigned long long nCount, const char* szFormat, ...);   // 0x0000000140139CD0

// 0x0000000141185860
long long sub_0000000141185860(char* szBuffer, unsigned long long nBufferSize, const char* szName, long long nValue)
{
    return sub_0000000140139CD0(szBuffer, nBufferSize, "%s:%lld|g\n", szName, nValue);
}
