// Skips whitespace and '%' comments up to the end of the buffer, then continues with the next parsing step.
struct Parser_140980400
{
    const char* pCur;
    void* pUnk08;
    const char* pEnd;                           // 0x10
};

void sub_000000014097E850(Parser_140980400* pParser, const char* pEnd, int n);   // 0x000000014097E850

// 0x0000000140980400
void sub_0000000140980400(Parser_140980400* pParser, int n)
{
    const char* p = pParser->pCur;
    const char* pEnd = pParser->pEnd;
    for (; p < pEnd; ++p)
    {
        unsigned char c = *p;
        if (c <= ' ' && ((1ull << c) & 0x100003601ull))
            continue;
        if (c != '%')
            break;
        while (*p != '\r' && *p != '\n' && ++p < pEnd)
            ;
    }
    pParser->pCur = p;
    sub_000000014097E850(pParser, pEnd, n);
}
