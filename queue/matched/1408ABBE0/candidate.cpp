#include <atomic>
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

struct Object_1408ABBE0
{
    char pad00[0xC8];
    std::atomic<unsigned char> nState;      // 0xC8
};
void sub_00000001408ABCE0(Object_1408ABBE0* pThis, Document_140758270* pDocument);   // 0x00000001408ABCE0

// Reads the JSON text, with or without a UTF-8 byte order mark, into the object and marks it as done.
// 0x00000001408ABBE0
void sub_00000001408ABBE0(Object_1408ABBE0* pThis, const char* pData, unsigned long long nSize)
{
    Document_140758270 tDocument;
    MemoryStream tMemory(pData, nSize);
    EncodedInputStream tInput(tMemory);
    tDocument.ParseStream(tInput);
    if (!tDocument.HasParseError())
        sub_00000001408ABCE0(pThis, &tDocument);
    pThis->nState.store(4);
}
