struct Token
{
    int nType;
    int nPad;
    long long nStart;
    long long nEnd;

    Token() {}
};

struct Cursor_141535440
{
    long long nPos;

    void Seek(long long nMark);   // 0x0000000141535BF0
};

struct Reader
{
    bool readToken(Token &token);   // 0x0000000141533830
    char aPad00[0x28];
    Cursor_141535440 tCursor;   // 0x28
    char aPad30[0x18];
    int nMark;                  // 0x48
};


// Reads tokens until one of type nStop (or the end) turns up, resetting the cursor to the mark after each
// failed read and once more at the end.
// 0x0000000141535440
bool sub_0000000141535440(Reader* pLexer, int nStop)
{
    int nMark = pLexer->nMark;
    Token tToken;
    do
    {
        if (!pLexer->readToken(*(Token*)(&tToken)))
            pLexer->tCursor.Seek(nMark);
    } while (tToken.nType != nStop && tToken.nType != 0);
    pLexer->tCursor.Seek(nMark);
    return false;
}
