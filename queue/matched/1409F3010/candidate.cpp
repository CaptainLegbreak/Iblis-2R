// Skips whitespace and '%' comments up to the end of the buffer, then continues with the next parsing step.
struct Parser_1409F3010
{
    const char* pCur;
    void* pUnk08;
    const char* pEnd;                           // 0x10
};

void sub_00000001409F1460(Parser_1409F3010* pParser, const char* pEnd, int n);   // 0x00000001409F1460

// 0x00000001409F3010
void sub_00000001409F3010(Parser_1409F3010* pParser, int n)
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
    sub_00000001409F1460(pParser, pEnd, n);
}
