extern wchar_t* g_0000000141C77C78;   // 0x0000000141C77C78
extern wchar_t g_0000000141C77620[];   // 0x0000000141C77620

// 0x0000000141504B44
wchar_t* sub_0000000141504B44()
{
    bool bInDoubleQuote = false;
    wchar_t* pCommandLine = g_0000000141C77C78 != 0 ? g_0000000141C77C78 : g_0000000141C77620;

    while (*pCommandLine > L' ' || (*pCommandLine != L'\0' && bInDoubleQuote))
    {
        if (*pCommandLine == L'"')
            bInDoubleQuote = !bInDoubleQuote;
        ++pCommandLine;
    }

    while (*pCommandLine != L'\0' && *pCommandLine <= L' ')
        ++pCommandLine;

    return pCommandLine;
}
