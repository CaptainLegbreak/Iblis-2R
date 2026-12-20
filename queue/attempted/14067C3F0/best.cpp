static inline bool IsConversion_14067C3F0(int c)
{
    return c == 'A' || c == 'C' || c == 'E' || c == 'F' || c == 'G' || c == 'X'
        || c == 'a' || c == 'c' || c == 'd' || c == 'e' || c == 'f' || c == 'g' || c == 'i'
        || c == 'n' || c == 'o' || c == 'p' || c == 's' || c == 'u' || c == 'x';
}

static inline bool IsFlag_14067C3F0(int c)
{
    return c == ' ' || c == '#' || c == '+' || c == '-' || c == '.';
}

static inline bool IsLength_14067C3F0(int c)
{
    return c == 'I' || c == 'L' || c == 'h' || c == 'j' || c == 'l' || c == 'q' || c == 't' || c == 'w' || c == 'z';
}

// Finds digit ch written straight after a '%' (past any flag or length characters) in a printf-style format.
// 0x000000014067C3F0
const char* sub_000000014067C3F0(const char* szFormat, char ch)
{
    bool bPercent = false;
    if (!szFormat)
        return nullptr;
    for (const char* p = szFormat; p && *p; ++p)
    {
        const int c = *p;
        if (c == '%')
            bPercent = !bPercent;
        else if (IsConversion_14067C3F0(c))
            bPercent = false;
        else if (IsFlag_14067C3F0(c) || IsLength_14067C3F0(c))
            ;
        else if (c >= '0' && c <= '9')
        {
            if (bPercent && c == ch)
                return p;
            bPercent = false;
        }
        else if (bPercent)
            bPercent = false;
    }
    return nullptr;
}
