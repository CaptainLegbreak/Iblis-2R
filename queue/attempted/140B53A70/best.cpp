double sub_00000001414F8B08(const char* pText, char** ppEnd);   // 0x00000001414F8B08
// iblis: differs called here with its real string arguments and double result

inline int ToLower_140B53A70(int c)
{
    if (c >= 'A' && c <= 'Z')
        c += 'a' - 'A';
    return c;
}

// Parses a double, also accepting "inf", "infinity" and "nan(...)" in any case; reports whether the result is infinite.
// 0x0000000140B53A70
double sub_0000000140B53A70(const char* pText, char** ppEnd, bool* pbInfinite)
{
    const char* p = pText;
    char c;
    do
        c = *p++;
    while (c == ' ' || (unsigned char)(c - 9) <= 4);
    char cSign = c;
    if (c == '+' || c == '-')
        c = *p++;
    if (c == 'I' || c == 'i')
    {
        if (ToLower_140B53A70(p[0]) == 'n' && ToLower_140B53A70(p[1]) == 'f')
        {
            p += 2;
            if (ToLower_140B53A70(p[0]) == 'i' && ToLower_140B53A70(p[1]) == 'n' && ToLower_140B53A70(p[2]) == 'i'
                && ToLower_140B53A70(p[3]) == 't' && ToLower_140B53A70(p[4]) == 'y')
                p += 5;
            if (ppEnd)
                *ppEnd = (char*)(p - 1);
            if (pbInfinite)
                *pbInfinite = false;
            return cSign == '-' ? -__builtin_huge_val() : __builtin_huge_val();
        }
    }
    else if (c == 'N' || c == 'n')
    {
        if (ToLower_140B53A70(p[0]) == 'a' && ToLower_140B53A70(p[1]) == 'n')
        {
            p += 2;
            if (*p++ == '(')
            {
                while (*p++ != ')')
                    ;
            }
            return __builtin_nan("");
        }
    }

    double dValue = sub_00000001414F8B08(pText, ppEnd);
    if (pbInfinite)
        *pbInfinite = dValue == __builtin_huge_val() || dValue == -__builtin_huge_val();
    return dValue;
}
