// Non-original inferred abstract string source; it is passed indirectly and is not modified by this parsing body.
struct Source_BC4F70{const char*text;};
inline unsigned int Digit_BC4F70(char c){if((unsigned char)(c-'0')<=9)return c-'0';if((unsigned char)(c-'a')<=25)return c-'a'+10;if((unsigned char)(c-'A')<=25)return c-'A'+10;return ~0u;}
// Parses a signed 32-bit number after optional white space and a sign. When it does not fit, gives the largest value (or,
// after '-', the smallest).
// 0x0000000140BC4DE0
int sub_0000000140BC4DE0(const Source_BC4F70* source)
{
    const char* text = source->text;
    char c = *text;
    const char* next = text + 1;
    char sign;
    for (;;)
    {
        sign = c;
        if (!(c == ' ' || (unsigned char)(c - 9) <= 4))
            break;
        c = *next++;
    }
    if (c == '+' || c == '-')
        c = *next++;
    bool overflow = false;
    int value = 0;
    for (;;)
    {
        auto digit = Digit_BC4F70(c);
        if (digit >= 10)
            break;
        int old = value;
        value = value * 10 + digit;
        if (value < old)
            overflow = true;
        c = *next++;
    }
    if (overflow)
    {
        int limit = sign != '-' ? 0x7FFFFFFF : (int)0x80000000;
        if (value == limit)
            overflow = false;
        else
            value = limit;
    }
    if (sign == '-' && !overflow)
        return -value;
    return value;
}
