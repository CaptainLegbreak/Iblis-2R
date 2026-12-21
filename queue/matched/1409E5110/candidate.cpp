typedef int FT_Int;
typedef unsigned int FT_UInt;

#define NEG_INT(x) (FT_Int)((FT_UInt)0 - (FT_UInt)(x))

// FreeType fixed2float (sfobjs.c): a 16.16 value as decimal text, at most five fraction digits.
// 0x00000001409E5110
char* sub_00000001409E5110(FT_Int fixed, char* buf)
{
    char* p;
    char* q;
    char tmp[5];

    FT_Int int_part;
    FT_Int frac_part;

    FT_Int i;

    p = buf;

    if (fixed == 0)
    {
        *p++ = '0';
        return p;
    }

    if (fixed < 0)
    {
        *p++ = '-';
        fixed = NEG_INT(fixed);
    }

    int_part = (fixed >> 16) & 0xFFFF;
    frac_part = fixed & 0xFFFF;

    q = tmp;
    while (int_part > 0)
    {
        *q++ = '0' + int_part % 10;
        int_part /= 10;
    }

    while (q > tmp)
        *p++ = *--q;

    if (!frac_part)
        return p;

    q = p;
    *p++ = '.';

    frac_part = frac_part * 10 + 5;

    for (i = 0; i < 5; i++)
    {
        *p++ = '0' + (char)(frac_part / 0x10000L);

        frac_part %= 0x10000L;
        if (!frac_part)
            break;

        frac_part *= 10;
    }

    p--;
    if (p - q == 5)
    {
        if (frac_part < 34480 * 10 && *p == '1')
            *p = '0';
        else if (frac_part == 17232 * 10 && *p & 1)
            *p -= 1;
        else if (frac_part < 17232 * 10 && *p != '0')
            *p -= 1;
    }

    while (*p == '0')
        *p-- = '\0';

    return p + 1;
}
