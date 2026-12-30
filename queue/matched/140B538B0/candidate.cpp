// Text to float with "inf", "infinity" and "nan(...)" read by hand; everything else goes to the C library's strtof.

extern "C" float strtof(const char*, char**);   // 0x00000001414F8B10
// iblis: differs this is the C library's own function: it returns the number in xmm0, and the jump that the other unit writes has no use for a result

static __forceinline bool IsUpper(int c)
{
    return c >= 65 && c <= 90;
}

static __forceinline int ToLower(int c)
{
    return IsUpper(c) ? c + 32 : c;
}

static __forceinline bool IsSpace(int c)
{
    return c == 32 || (c >= 9 && c <= 13);
}

union FloatBits
{
    unsigned int n;
    float f;
};

static __forceinline float BitsToFloat(unsigned int n)
{
    FloatBits b;
    b.n = n;
    return b.f;
}

// 0x0000000140B538B0
float sub_0000000140B538B0(const char* s, char** ppEnd, bool* pRangeError)
{
    const char* pText = s;
    char c = *s++;
    while (IsSpace(c))
        c = *s++;
    bool negate = false;
    if (c == '-')
        negate = true;
    if (c == '-' || c == '+')
        c = *s++;
    if (c == 'i' || c == 'I')
    {
        if (ToLower(s[0]) == 'n' && ToLower(s[1]) == 'f')
        {
            s += 2;
            if (ToLower(s[0]) == 'i' && ToLower(s[1]) == 'n' && ToLower(s[2]) == 'i' && ToLower(s[3]) == 't' && ToLower(s[4]) == 'y')
                s += 5;
            if (ppEnd)
                *ppEnd = (char*)(s - 1);
            if (pRangeError)
                *pRangeError = false;
            return negate ? -BitsToFloat(0x7F800000) : BitsToFloat(0x7F800000);
        }
    }
    else if (c == 'n' || c == 'N')
    {
        if (ToLower(s[0]) == 'a' && ToLower(s[1]) == 'n')
        {
            s += 2;
            c = *s++;
            if (c == '(')
            {
                do
                    c = *s++;
                while (c != ')');
            }
            return BitsToFloat(0x7FC00000);
        }
    }
    float result = strtof(pText, ppEnd);
    if (pRangeError)
        *pRangeError = result == BitsToFloat(0x7F800000) || result == -BitsToFloat(0x7F800000);
    return result;
}
