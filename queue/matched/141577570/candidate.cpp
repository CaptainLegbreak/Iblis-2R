struct lconv_141577570
{
    char* decimal_point;
};

struct LocInfo_141577570
{
    char pad00[0xF8];
    lconv_141577570* lconv;     // 0xF8
};

struct Locale_141577570
{
    LocInfo_141577570* locinfo;
};

// UCRT cvt.cpp's crop_zeroes: strips trailing zeroes after the radix point.
// 0x0000000141577570
void crop_zeroes(char* const buffer, Locale_141577570* const locale)
{
    char const radix_point = *locale->locinfo->lconv->decimal_point;

    char* p = buffer;
    while (*p && *p != radix_point)
        ++p;

    if (*p++ == '\0')
        return;

    while (*p && *p != 'e' && *p != 'E')
        ++p;

    char* stop = p;
    --p;

    while (*p == '0')
        --p;

    if (*p == radix_point)
        --p;

    while ((*++p = *stop++) != '\0')
    {
    }
}
