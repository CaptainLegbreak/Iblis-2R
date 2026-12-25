// RapidJSON's stream over a buffer, and the one that skips a UTF-8 byte order mark on top of it.
struct MemoryStream
{
    const char* pSource;                    // 0x00
    const char* pBegin;                     // 0x08
    const char* pEnd;                       // 0x10
    unsigned long long nSize;               // 0x18

    MemoryStream(const char* p, unsigned long long n) : pSource(p), pBegin(p), pEnd(p + n), nSize(n) {}
    char Peek() const { return pSource == pEnd ? '\0' : *pSource; }
    char Take() { return pSource == pEnd ? '\0' : *pSource++; }
};
struct EncodedInputStream
{
    MemoryStream& tStream;                  // 0x00

    EncodedInputStream(MemoryStream& t) : tStream(t)
    {
        if (static_cast<unsigned char>(tStream.Peek()) == 0xEF)
            tStream.Take();
        if (static_cast<unsigned char>(tStream.Peek()) == 0xBB)
            tStream.Take();
        if (static_cast<unsigned char>(tStream.Peek()) == 0xBF)
            tStream.Take();
    }
};

struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0
    char aData[0x30];
};
struct Document_140758270
{
    char aUnk00[0x10];                      // 0x00
    char aUnk10[0x10];                      // 0x10
    Member_0000000140064AF0 tStack;         // 0x20
    int nParseError;                        // 0x50
    unsigned long long nErrorOffset;        // 0x58

    Document_140758270();   // 0x0000000140063E90
    ~Document_140758270() { Clear(); }
    void Clear();   // 0x0000000140064970
    Document_140758270& ParseStream(EncodedInputStream& tInput);   // 0x0000000140758270
    bool HasParseError() const { return nParseError != 0; }
};

struct Text_140152D30
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

bool sub_0000000140152E30(Document_140758270* pDocument, void* pResult);   // 0x0000000140152E30

// Reads a JSON text, with or without a UTF-8 byte order mark, and hands the document on.
// 0x0000000140152D30
bool sub_0000000140152D30(const Text_140152D30* pText, void* pResult)
{
    bool bRead = false;
    Document_140758270 tDocument;
    const char* const pData = pText->pData;
    const unsigned long long nSize = pText->nSize;
    MemoryStream tMemory(pData, nSize);
    EncodedInputStream tInput(tMemory);
    tDocument.ParseStream(tInput);
    if (!tDocument.HasParseError())
        bRead = sub_0000000140152E30(&tDocument, pResult);
    return bRead;
}
