extern const unsigned char g_000000014162AF98[]; // 0x000000014162AF98

static inline bool IsAsciiAlpha(unsigned char c)
{
    return (unsigned char)((c | 0x20) - 'a') <= 'z' - 'a';
}

static inline bool IsPathChar(unsigned char c)
{
    return (g_000000014162AF98[c >> 3] & (1 << (c & 7))) != 0;
}

// 0x000000014149F340
int sub_000000014149F340(int nState, unsigned char c)
{
    if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f')
        return 1;

    switch (nState)
    {
    case 0x14:
        if (c == '/' || c == '*')
            return 0x1B;
        if (IsAsciiAlpha(c))
            return 0x15;
        return 1;
    case 0x15:
        if (IsAsciiAlpha(c))
            return nState;
        if (c == ':')
            return 0x16;
        return 1;
    case 0x16:
        if (c == '/')
            return 0x17;
        return 1;
    case 0x17:
        if (c == '/')
            return 0x18;
        return 1;
    case 0x1A:
        if (c == '@')
            return 1;
    case 0x18:
    case 0x19:
        if (c == '/')
            return 0x1B;
        if (c == '?')
            return 0x1C;
        if (c == '@')
            return 0x1A;
        if (IsAsciiAlpha(c))
            return 0x19;
        if (c == '!' || c == '$' || c == '%' || c == '&' || c == '\'' || c == '(' || c == ')' || c == '*' ||
            c == '+' || c == ',' || c == '-' || c == '.' || (c >= '0' && c <= '9') || c == ':' || c == ';' ||
            c == '=' || c == '[' || c == ']' || c == '_' || c == '~')
            return 0x19;
        return 1;
    case 0x1B:
        if (IsPathChar(c))
            return nState;
        if (c == '#')
            return 0x1E;
        if (c == '?')
            return 0x1C;
        return 1;
    case 0x1C:
    case 0x1D:
        if (IsPathChar(c))
            return 0x1D;
        if (c != '#')
        {
            if (c == '?')
                return 0x1D;
            return 1;
        }
        return 0x1E;
    case 0x1E:
        if (IsPathChar(c))
            return 0x1F;
        if (c == '#')
            return nState;
        if (c == '?')
            return 0x1F;
        return 1;
    case 0x1F:
        if (IsPathChar(c) || c == '#' || c == '?')
            return nState;
        return 1;
    }
    return 1;
}
