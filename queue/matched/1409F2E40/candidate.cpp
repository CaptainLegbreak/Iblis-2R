// Skips whitespace (NUL, tab, line feed, carriage return, space) and %-comments up to the end of their line, then
// reads the next token.
struct Lexer_1409F2E40
{
    unsigned char* pCursor;   // 0x00
    void* p08;   // 0x08
    unsigned char* pEnd;   // 0x10
};
void sub_00000001409F13D0(Lexer_1409F2E40* pLexer);   // 0x00000001409F13D0

// 0x00000001409F2E40
void sub_00000001409F2E40(Lexer_1409F2E40* pLexer)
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
    sub_00000001409F13D0(pLexer);
}
