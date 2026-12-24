// Non-zero for the characters the scan stops at.
extern unsigned char g_0000000141CFAF80[256];   // 0x0000000141CFAF80

// Skips the backslash escape at nIndex: a line break pair (CR LF or LF CR) counts as one escape.
inline unsigned int SkipEscape_140782E70(const char* pText, unsigned int nIndex)
{
    unsigned short nPair = *reinterpret_cast<const unsigned short*>(pText + nIndex);
    if (nPair == 0x0A0D || nPair == 0x0D0A)
        ++nIndex;
    return nIndex + 1;
}

// Scans past the rest of a braced block (the opening brace already read), skipping quoted strings and escapes;
// returns the index of the closing brace, or of the terminating NUL.
// 0x0000000140782E70
unsigned int sub_0000000140782E70(const char* pText, unsigned int nIndex)
{
    unsigned int nDepth = 1;
    unsigned int nPos;
    for (;;)
    {
        nPos = nIndex;
        unsigned int c = (unsigned char)pText[nIndex++];
        if (!g_0000000141CFAF80[c])
            continue;
        if (c == '"')
        {
            for (unsigned char d = pText[nIndex]; d && d != '"'; d = pText[nIndex])
            {
                ++nIndex;
                if (d == '\\')
                    nIndex = SkipEscape_140782E70(pText, nIndex);
            }
            if (pText[nIndex] == '"')
                ++nIndex;
            continue;
        }
        if (c == '}')
        {
            if (--nDepth == 0)
                break;
            continue;
        }
        if (c == '{')
        {
            ++nDepth;
            continue;
        }
        if (c == '\\')
        {
            nIndex = SkipEscape_140782E70(pText, nIndex);
            continue;
        }
        if (!c)
            break;
    }
    return nPos;
}
