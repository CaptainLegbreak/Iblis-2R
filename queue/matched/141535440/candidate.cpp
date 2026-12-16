struct Token_141535440
{
    int nType;
    int nPad;
    long long nStart;
    long long nEnd;

    Token_141535440() {}
};

struct Cursor_141535440
{
    long long nPos;

    void Seek(long long nMark);   // 0x0000000141535BF0
};

struct Lexer_141535440
{
    char aPad00[0x28];
    Cursor_141535440 tCursor;   // 0x28
    char aPad30[0x18];
    int nMark;                  // 0x48
};

bool sub_0000000141533830(Lexer_141535440* pLexer, Token_141535440* pToken);   // 0x0000000141533830

// Reads tokens until one of type nStop (or the end) turns up, resetting the cursor to the mark after each
// failed read and once more at the end.
// 0x0000000141535440
bool sub_0000000141535440(Lexer_141535440* pLexer, int nStop)
{
    int nMark = pLexer->nMark;
    Token_141535440 tToken;
    do
    {
        if (!sub_0000000141533830(pLexer, &tToken))
            pLexer->tCursor.Seek(nMark);
    } while (tToken.nType != nStop && tToken.nType != 0);
    pLexer->tCursor.Seek(nMark);
    return false;
}
