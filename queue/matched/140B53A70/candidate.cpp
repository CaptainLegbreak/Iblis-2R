// Text to double with "inf", "infinity" and "nan(...)" read by hand; everything else goes to the C library's strtod.

extern "C" double strtod(const char*, char**);   // 0x00000001414F8B08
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

union DoubleBits
{
    unsigned long long n;
    double f;
};

static __forceinline double BitsToDouble(unsigned long long n)
{
    DoubleBits b;
    b.n = n;
    return b.f;
}

// 0x0000000140B53A70
double sub_0000000140B53A70(const char* s, char** ppEnd, bool* pRangeError)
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
            return negate ? -BitsToDouble(0x7FF0000000000000ull) : BitsToDouble(0x7FF0000000000000ull);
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
            return BitsToDouble(0x7FF8000000000000ull);
        }
    }
    double result = strtod(pText, ppEnd);
    if (pRangeError)
        *pRangeError = result == BitsToDouble(0x7FF0000000000000ull) || result == -BitsToDouble(0x7FF0000000000000ull);
    return result;
}
