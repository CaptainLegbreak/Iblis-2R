extern wchar_t* g_0000000141D66E80;   // 0x0000000141D66E80
extern wchar_t g_0000000141D66820[];   // 0x0000000141D66820

// 0x0000000141593204
wchar_t* sub_0000000141593204()
{
    bool bInDoubleQuote = false;
    wchar_t* pCommandLine = g_0000000141D66E80 != 0 ? g_0000000141D66E80 : g_0000000141D66820;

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
