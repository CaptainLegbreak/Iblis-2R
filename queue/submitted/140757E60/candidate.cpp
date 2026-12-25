struct Cursor_140479FA0
{
    const unsigned char* pCur;              // 0x00
    const unsigned char* pBegin;            // 0x08
    const unsigned char* pEnd;              // 0x10
    unsigned long long nSize;               // 0x18

    Cursor_140479FA0(const char* p, unsigned long long n) : pCur((const unsigned char*)p), pBegin((const unsigned char*)p), pEnd((const unsigned char*)p + n), nSize(n) {}
    unsigned char Peek() const { return *pCur; }
};
// rapidjson's EncodedInputStream<UTF8<>, MemoryStream>: skips a byte order mark.
struct Stream_1407583D0
{
    Cursor_140479FA0* pCursor;              // 0x00

    void SkipMark()
    {
        if (Peek() == '\xEF')
            ++pCursor->pCur;
        if (Peek() == '\xBB')
            ++pCursor->pCur;
        if (Peek() == '\xBF')
            ++pCursor->pCur;
    }
    char Peek() const { return pCursor->pCur == pCursor->pEnd ? '\0' : (char)*pCursor->pCur; }
};
struct Document_140758270
{
    char a00[0x50];
    int nCode;                              // 0x50
    unsigned long long nOffset;             // 0x58
};
Document_140758270& sub_0000000140758270(Document_140758270& tDocument, Stream_1407583D0& is);   // 0x0000000140758270

// Parses a JSON text; whether it went without an error. The last argument's value is never read: only its place is used, for the stream
// (the one caller doesn't set it).
// 0x0000000140757E60
bool sub_0000000140757E60(Document_140758270& tDocument, const char* pText, unsigned long long nSize, Cursor_140479FA0* pCursor)
{
    Cursor_140479FA0 tCursor(pText, nSize);
    pCursor = &tCursor;
    Stream_1407583D0& is = reinterpret_cast<Stream_1407583D0&>(pCursor);
    is.SkipMark();
    sub_0000000140758270(tDocument, is);
    return tDocument.nCode == 0;
}
