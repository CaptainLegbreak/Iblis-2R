union Token
{
    void* pointer;
    int integer;
};

static char ToLowerAscii(char c)
{
    if (0x41 <= c && c <= 0x5A)
        c = (char)(c + 0x20);
    return c;
}

// Tells whether two hash table keys hold the same string, ignoring ASCII case.
// 0x00000001413A65E0
signed char sub_00000001413A65E0(const Token key1, const Token key2)
{
    const char* p1 = (const char*)key1.pointer;
    const char* p2 = (const char*)key2.pointer;
    if (p1 == p2)
        return 1;
    if (p1 == nullptr || p2 == nullptr)
        return 0;
    while (*p1 != 0 && ToLowerAscii(*p1) == ToLowerAscii(*p2))
    {
        ++p1;
        ++p2;
    }
    return (signed char)(*p1 == *p2);
}
