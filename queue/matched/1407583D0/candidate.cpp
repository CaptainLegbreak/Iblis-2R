// JSON reader: skips whitespace and /* */ or // comments, recording a syntax error
// (code 17 with the offset) when a comment is malformed or never closed.

struct Cursor_140479FA0 { const unsigned char* pCur; const unsigned char* pBegin; const unsigned char* pEnd; };

namespace {
// 0x0000000140479FA0
__declspec(noinline) unsigned char sub_0000000140479FA0(Cursor_140479FA0** ppCursor)
{
    Cursor_140479FA0* pCursor = *ppCursor;
    if (pCursor->pCur == pCursor->pEnd)
        return 0;
    return *pCursor->pCur;
}
}

struct Stream_1407583D0
{
    Cursor_140479FA0* pCursor;

    char Peek() { return sub_0000000140479FA0(&pCursor); }
    unsigned char Take()
    {
        Cursor_140479FA0* p = pCursor;
        if (p->pCur == p->pEnd)
            return 0;
        return *p->pCur++;
    }
    void Skip()
    {
        Cursor_140479FA0* p = pCursor;
        if (p->pCur != p->pEnd)
            ++p->pCur;
    }
    unsigned long long Tell() { return pCursor->pCur - pCursor->pBegin; }
};

static __forceinline char PeekAt_1407583D0(Stream_1407583D0& is)
{
    Cursor_140479FA0* p = is.pCursor;
    return p->pCur != p->pEnd ? (char)*p->pCur : '\0';
}
static __forceinline bool Consume_1407583D0(Stream_1407583D0& is, char c)
{
    if (PeekAt_1407583D0(is) == c)
    {
        is.Skip();
        return true;
    }
    return false;
}

static __forceinline void SkipWhitespace_1407583D0(Stream_1407583D0& is)
{
    char c;
    while ((c = is.Peek()) == ' ' || c == '\n' || c == '\r' || c == '\t')
        is.Skip();
}

struct Reader_1407583D0
{
    unsigned char aPad[0x30];
    int nErrorCode;
    unsigned long long nErrorOffset;

    void SkipWhitespaceAndComments(Stream_1407583D0& is);
};

// 0x00000001407583D0
void Reader_1407583D0::SkipWhitespaceAndComments(Stream_1407583D0& is)
{
    SkipWhitespace_1407583D0(is);
    while (Consume_1407583D0(is, '/'))
    {
        if (Consume_1407583D0(is, '*'))
        {
            while (true)
            {
                if (is.Peek() == 0)
                {
                    nErrorOffset = is.Tell();
                    nErrorCode = 17;
                    return;
                }
                else if (Consume_1407583D0(is, '*'))
                {
                    if (Consume_1407583D0(is, '/'))
                        break;
                }
                else
                    is.Skip();
            }
        }
        else if (Consume_1407583D0(is, '/'))
        {
            while (is.Peek() != 0 && is.Take() != '\n')
            {
            }
        }
        else
        {
            nErrorOffset = is.Tell();
            nErrorCode = 17;
            return;
        }
        SkipWhitespace_1407583D0(is);
    }
}
