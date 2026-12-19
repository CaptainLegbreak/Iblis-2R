// JSON reader: skips whitespace and /* */ or // comments, recording a syntax error
// (code 17 with the offset) when a comment is malformed or never closed.

struct Cursor_1404C5F20 { const unsigned char* pCur; const unsigned char* pBegin; const unsigned char* pEnd; };

// 0x00000001404C5F20
__declspec(noinline) unsigned char sub_00000001404C5F20(Cursor_1404C5F20** ppCursor)
{
    Cursor_1404C5F20* pCursor = *ppCursor;
    if (pCursor->pCur == pCursor->pEnd)
        return 0;
    return *pCursor->pCur;
}

struct Stream_1407C9110
{
    Cursor_1404C5F20* pCursor;

    unsigned char Peek() { return sub_00000001404C5F20(&pCursor); }
    unsigned char Take()
    {
        Cursor_1404C5F20* p = pCursor;
        if (p->pCur == p->pEnd)
            return 0;
        return *p->pCur++;
    }
    void Skip()
    {
        Cursor_1404C5F20* p = pCursor;
        if (p->pCur != p->pEnd)
            ++p->pCur;
    }
    unsigned long long Tell() { return pCursor->pCur - pCursor->pBegin; }
};

static __forceinline bool Consume_1407C9110(Stream_1407C9110& is, unsigned char c)
{
    Cursor_1404C5F20* p = is.pCursor;
    if (p->pCur != p->pEnd && *p->pCur == c)
    {
        ++p->pCur;
        return true;
    }
    return false;
}

static __forceinline void SkipWhitespace_1407C9110(Stream_1407C9110& is)
{
    unsigned char c;
    while ((c = is.Peek()) == ' ' || c == '\n' || c == '\r' || c == '\t')
        is.Skip();
}

struct Reader_1407C9110
{
    unsigned char aPad[0x30];
    int nErrorCode;
    unsigned long long nErrorOffset;

    void SkipWhitespaceAndComments(Stream_1407C9110& is);
};

// 0x00000001407C9110
void Reader_1407C9110::SkipWhitespaceAndComments(Stream_1407C9110& is)
{
    SkipWhitespace_1407C9110(is);
    while (Consume_1407C9110(is, '/'))
    {
        if (Consume_1407C9110(is, '*'))
        {
            while (true)
            {
                if (is.Peek() == 0)
                {
                    nErrorCode = 17;
                    nErrorOffset = is.Tell();
                    return;
                }
                else if (Consume_1407C9110(is, '*'))
                {
                    if (Consume_1407C9110(is, '/'))
                        break;
                }
                else
                    is.Skip();
            }
        }
        else if (Consume_1407C9110(is, '/'))
        {
            while (is.Peek() != 0 && is.Take() != '\n')
            {
            }
        }
        else
        {
            nErrorCode = 17;
            nErrorOffset = is.Tell();
            return;
        }
        SkipWhitespace_1407C9110(is);
    }
}
