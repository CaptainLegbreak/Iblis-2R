// Skips whitespace (NUL, tab, line feed, carriage return, space) and %-comments up to the end of their line, then
// reads the next token.
struct Lexer_140980230
{
    unsigned char* pCursor;   // 0x00
    void* p08;   // 0x08
    unsigned char* pEnd;   // 0x10
};
void sub_000000014097E7C0(Lexer_140980230* pLexer);   // 0x000000014097E7C0

// 0x0000000140980230
void sub_0000000140980230(Lexer_140980230* pLexer)
{
    unsigned char* pEnd = pLexer->pEnd;
    unsigned char* p = pLexer->pCursor;
    while (p < pEnd)
    {
        unsigned char c = *p;
        if (c > ' ' || !((1ull << c) & 0x100003601ull))
        {
            if (c != '%')
                break;
            do
            {
                if (*p == '\r' || *p == '\n')
                    break;
                ++p;
            } while (p < pEnd);
        }
        ++p;
    }
    pLexer->pCursor = p;
    sub_000000014097E7C0(pLexer);
}
