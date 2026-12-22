// iblis: lang:c
// Curl_strcasecompare of libcurl's lib/strcase.c, with Curl_raw_toupper inlined.
static char raw_toupper(char in)
{
    if (in >= 'a' && in <= 'z')
        return (char)('A' + in - 'a');
    return in;
}

// 0x0000000140BA0270
int sub_0000000140BA0270(const char* first, const char* second)
{
    while (*first && *second)
    {
        if (raw_toupper(*first) != raw_toupper(*second))
            break;
        first++;
        second++;
    }
    return raw_toupper(*first) == raw_toupper(*second);
}
