// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// blz::string: 24 bytes of header, then a 16-byte inline buffer.
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
    __forceinline String(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline String(const String& t) { sub_000000014005CDA0((String_140035890*)this, t.pData, t.nSize); }
    ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18
};
// The library's string stream: a stream with a virtual ios base over a buffer that writes into a string.
struct StreamBuffer
{
    StreamBuffer() : pGetStart(nullptr), pGet(nullptr), pGetEnd(nullptr), pPutStart(nullptr), pPut(nullptr), pPutEnd(nullptr) {}
    ~StreamBuffer() {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;

    char* pGetStart;    // 0x08
    char* pGet;         // 0x10
    char* pGetEnd;      // 0x18
    char* pPutStart;    // 0x20
    char* pPut;         // 0x28
    char* pPutEnd;      // 0x30
};
struct StringBuffer : StreamBuffer   // vtable 0x0000000141732118
{
    explicit StringBuffer(int nOpenMode) : nMode(nOpenMode) {}
    ~StringBuffer();   // 0x00000001403265B0
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326920

    String GetText()
    {
        const unsigned long long nLength = pPut - pPutStart;
        if (nLength > tText.nSize)
        {
            tText.pData[nLength] = 0;
            tText.nSize = nLength;
        }
        return String(tText.pData, tText.nSize);
    }

    String tText;   // 0x38
    int nMode;      // 0x60
};
struct IosBase
{
    IosBase() : pBuffer(nullptr), nState(0) {}
    ~IosBase() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x0000000140322CB0

    void Init(StreamBuffer* p) { pBuffer = p; nState = p == nullptr; }

    StreamBuffer* pBuffer;   // 0x08
    int nState;              // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct OutStream : virtual IosBase   // vtable 0x0000000141732110
{
    explicit OutStream(StreamBuffer* p) { Init(p); }
    ~OutStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326AF0
};
struct StringStream : OutStream   // vtable 0x0000000141792910
{
    StringStream() : OutStream(&tBuffer), tBuffer(0x10) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140C804E0

    StringBuffer tBuffer;   // 0x08
};


struct InStream : virtual IosBase   // vtable 0x0000000141732030
{
    explicit InStream(StreamBuffer* p) : nRead(0) { Init(p); }
    ~InStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326B60

    unsigned long long nRead;               // 0x08
};
struct InOutStream : InStream, OutStream   // vtable 0x00000001417320B8
{
    explicit InOutStream(StreamBuffer* p) : InStream(p), OutStream(p) {}
    ~InOutStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326A50
};
// The stream that reads and writes its text.
struct StringInOutStream : InOutStream   // vtable 0x00000001417320E8
{
    __forceinline StringInOutStream() : InOutStream(&tBuffer), tBuffer(0x18) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001403269E0

    StringBuffer tBuffer;                   // 0x18
};
// The stream as a local: a wrapper's constructor stands for the stream's own, whose hidden "most derived" argument the link dropped.
struct TextStream
{
    StringInOutStream tStream;

    TextStream();   // 0x0000000140326780
};
struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60
sub_0000000140326C60_Stream* sub_0000000140326CD0(sub_0000000140326C60_Stream* pThis, const char* pString);   // 0x0000000140326CD0
struct OutStream_140326880;
OutStream_140326880* sub_0000000140326880(OutStream_140326880* pStream, unsigned long long nValue);   // 0x0000000140326880
inline OutStream& operator<<(OutStream& tStream, const String& tText) { return *(OutStream*)sub_0000000140326C60((sub_0000000140326C60_Stream*)&tStream, tText.pData, tText.nSize); }
template <int N> inline OutStream& operator<<(OutStream& tStream, const char (&szText)[N]) { return *(OutStream*)sub_0000000140326C60((sub_0000000140326C60_Stream*)&tStream, szText, N - 1); }
template <class T> inline OutStream& operator<<(OutStream& tStream, T* const& szText) { return *(OutStream*)sub_0000000140326CD0((sub_0000000140326C60_Stream*)&tStream, szText); }
inline OutStream& operator<<(OutStream& tStream, unsigned long long nValue) { return *(OutStream*)sub_0000000140326880((OutStream_140326880*)&tStream, nValue); }

struct Node
{
    void* p00;                              // 0x00
    String tKey;                            // 0x08
    String tValue;                          // 0x30
};
struct NodeIterator
{
    Node* pNode;                            // 0x00
    void* ppBucket;                         // 0x08
    void* ppEnd;                            // 0x10

    NodeIterator();
    NodeIterator(const NodeIterator& t);
};
// The request's headers by name.
struct Headers
{
    // noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
    __declspec(noalias) NodeIterator Find(const String& tKey) const;   // 0x00000001414F8C80
};
// The parts of the body.
struct Parts
{
    const String* pData;                    // 0x00
    unsigned long long nCount;              // 0x08

    const String* begin() const { return pData; }
    const String* end() const { return pData + nCount; }
};

inline const Node* FindHeader(const Headers& tHeaders, const String& tKey)
{
    const NodeIterator it = tHeaders.Find(tKey);
    return it.pNode;
}
// Puts a telemetry request's parts into one body, each behind the boundary and headers of its own.
// 0x00000001414FF840
String sub_00000001414FF840(const Headers& tHeaders, const Parts& tParts)
{
    const Node* const pNode = FindHeader(tHeaders, String("Content-Type", 12));
    const String tType = pNode ? String(pNode->tValue.pData, pNode->tValue.nSize) : String("application/octet-stream", 24);
    TextStream tText;
    OutStream& tOut = tText.tStream;
    const char* const szNewLine = "\r\n";
    const char* const szBoundary = "telem-boundary";
    for (const String& tPart : tParts)
    {
        const unsigned long long nSize = tPart.nSize;
        tOut << "\r\n" << "--" << szBoundary << szNewLine << "Content-Transfer-Encoding: binary" << szNewLine << "Content-Type: " << tType << szNewLine
             << "Content-Length: " << nSize << szNewLine << szNewLine;
        tOut << tPart;
    }
    tOut << "\r\n" << "--" << szBoundary << "--" << szNewLine;
    return tText.tStream.tBuffer.GetText();
}
