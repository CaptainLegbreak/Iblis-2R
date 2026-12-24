struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// blz::string: 24 bytes of header, then a 16-byte inline buffer.
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
    String(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    char aBuffer[16];               // 0x18
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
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
struct StringBuffer : StreamBuffer   // vtable 0x0000000141645A68
{
    explicit StringBuffer(int nOpenMode) : nMode(nOpenMode) {}
    ~StringBuffer();   // 0x00000001402DD0C0
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD430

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
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x00000001402D97C0

    void Init(StreamBuffer* p) { pBuffer = p; nState = p == nullptr; }

    StreamBuffer* pBuffer;   // 0x08
    int nState;              // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct OutStream : virtual IosBase   // vtable 0x0000000141645B18
{
    explicit OutStream(StreamBuffer* p) { Init(p); }
    ~OutStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD600
};
struct StringStream : OutStream   // vtable 0x00000001416A5050
{
    StringStream() : OutStream(&tBuffer), tBuffer(0x10) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140C04BB0

    StringBuffer tBuffer;   // 0x08
};


struct InStream : virtual IosBase   // vtable 0x00000001416459C8
{
    explicit InStream(StreamBuffer* p) : nRead(0) { Init(p); }
    ~InStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD670

    unsigned long long nRead;               // 0x08
};
struct InOutStream : InStream, OutStream   // vtable 0x0000000141645A58
{
    explicit InOutStream(StreamBuffer* p) : InStream(p), OutStream(p) {}
    ~InOutStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD560
};
// The stream that reads and writes its text.
struct StringInOutStream : InOutStream   // vtable 0x0000000141645AF0
{
    __forceinline StringInOutStream() : InOutStream(&tBuffer), tBuffer(0x18) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD4F0

    StringBuffer tBuffer;                   // 0x18
};
namespace
{
// The stream as a local. Its constructor stands in this file because the original's compiler knew which registers it leaves alone, and it
// is a wrapper's because the link dropped the hidden "most derived" argument of the stream's own.
struct TextStream
{
    StringInOutStream tStream;

    TextStream();
};
// 0x00000001402DD290
__declspec(noinline) TextStream::TextStream() {}
}

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770
sub_00000001402DD770_Stream* sub_00000001402DD7E0(sub_00000001402DD770_Stream* pThis, const char* pString);   // 0x00000001402DD7E0
struct OutStream_1402DD390;
OutStream_1402DD390* sub_00000001402DD390(OutStream_1402DD390* pStream, unsigned long long nValue);   // 0x00000001402DD390
inline OutStream& operator<<(OutStream& tStream, const StringView& tText) { return *(OutStream*)sub_00000001402DD770((sub_00000001402DD770_Stream*)&tStream, tText.pData, tText.nSize); }
inline OutStream& operator<<(OutStream& tStream, const String& tText) { return *(OutStream*)sub_00000001402DD770((sub_00000001402DD770_Stream*)&tStream, tText.pData, tText.nSize); }
template <int N> inline OutStream& operator<<(OutStream& tStream, const char (&szText)[N]) { return *(OutStream*)sub_00000001402DD770((sub_00000001402DD770_Stream*)&tStream, szText, N - 1); }
template <class T> inline OutStream& operator<<(OutStream& tStream, T* const& szText) { return *(OutStream*)sub_00000001402DD7E0((sub_00000001402DD770_Stream*)&tStream, szText); }
inline OutStream& operator<<(OutStream& tStream, unsigned long long nValue) { return *(OutStream*)sub_00000001402DD390((OutStream_1402DD390*)&tStream, nValue); }
sub_00000001402DD770_Stream* sub_00000001410C89A0(sub_00000001402DD770_Stream* pStream, long nValue);   // 0x00000001410C89A0
inline OutStream& operator<<(OutStream& tStream, long nValue) { return *(OutStream*)sub_00000001410C89A0((sub_00000001402DD770_Stream*)&tStream, nValue); }
struct SecHandle_1413AB920
{
    unsigned long long nLower;
    unsigned long long nUpper;
};
struct SecBuffer_1413AB920
{
    unsigned long nSize;                    // 0x00
    unsigned long nType;                    // 0x04
    void* pData;                            // 0x08
};
struct SecBufferDesc_1413AB920
{
    unsigned long nVersion;                 // 0x00
    unsigned long nBuffers;                 // 0x04
    SecBuffer_1413AB920* pBuffers;                  // 0x08
};
struct SecurityFunctionTable_1413AB920
{
    char aPad00[0x30];
    long (*InitializeSecurityContextA)(SecHandle_1413AB920* phCredential, SecHandle_1413AB920* phContext, char* szTarget, unsigned long nFlags, unsigned long nReserved1,
        unsigned long nDataRep, SecBufferDesc_1413AB920* pInput, unsigned long nReserved2, SecHandle_1413AB920* phNewContext, SecBufferDesc_1413AB920* pOutput, unsigned long* pAttributes, long long* pExpiry);   // 0x30
    char aPad38[0x58 - 0x38];
    long (*QueryContextAttributesA)(SecHandle_1413AB920* phContext, unsigned long nAttribute, void* pBuffer);   // 0x58
};
struct SchannelApi_1413ABDD0
{
    void* p00;
    SecurityFunctionTable_1413AB920* pTable;        // 0x08
};
SchannelApi_1413ABDD0* sub_00000001413AE050();   // 0x00000001413AE050
// iblis: differs its own function names only the fields that it fills
void sub_00000001413B03F0(void* pSsl, int nLevel, const char* szMessage);   // 0x00000001413B03F0
// iblis: differs its own function knows the object only by what it reads
struct Span_1413AB920
{
    char* pData;
    unsigned long long nSize;

    Span_1413AB920(char* p, unsigned long long n) : pData(p), nSize(n) {}
};
struct Range_1413AB920
{
    void* pData;
    unsigned long long nSize;
};
struct Buffers_1413AB920
{
    char pad00[0x10];
    char* pOut;                             // 0x10
    unsigned long long nOutCapacity;        // 0x18
    void* p20;                              // 0x20
    unsigned long long nOut;                // 0x28

    Span_1413AB920 Free() const
    {
        unsigned long long nUsed = nOut;
        return Span_1413AB920(pOut + nUsed, nOutCapacity - nUsed);
    }
};
struct Context_1413AB920
{
    char pad00[0x38];
    int nState;                             // 0x38
    bool bSentHello;                        // 0x3C
    SecHandle_1413AB920 hCredential;                // 0x40
    SecHandle_1413AB920 hContext;                   // 0x50
    unsigned long aStreamSizes[5];          // 0x60

    int sub_00000001413AB920(Buffers_1413AB920& tBuffers);
    int sub_00000001413ABBB0(Buffers_1413AB920& tBuffers);   // 0x00000001413ABBB0
};
// Takes the handshake one step further.
// 0x00000001413AB920
int Context_1413AB920::sub_00000001413AB920(Buffers_1413AB920& tBuffers)
{
    if (nState != 1)
        return nState ? 4 : 0;
    if (!bSentHello)
    {
        SecBuffer_1413AB920 tOut;
        unsigned long long nUsed = tBuffers.nOut;
        Range_1413AB920 t; t.nSize = tBuffers.nOutCapacity - nUsed; t.pData = tBuffers.pOut + nUsed;
        tOut.nSize = (unsigned long)t.nSize; tOut.nType = 2; tOut.pData = t.pData;
        SecBufferDesc_1413AB920 tDesc;
        tDesc.nBuffers = 1;
        tDesc.pBuffers = &tOut;
        tDesc.nVersion = 0;
        unsigned long nAttributes = 0;
        long long nExpiry;
        long nStatus = sub_00000001413AE050()->pTable->InitializeSecurityContextA(&hCredential, nullptr, nullptr, 0xC01C, 0, 0x10, nullptr, 0, &hContext, &tDesc, &nAttributes, &nExpiry);
        if (nStatus != 0x90312)
        {
            TextStream tText_;
            StringInOutStream& tStream = tText_.tStream;
            tStream << "SChannel GetClientHello failed: " << nStatus;
            sub_00000001413B03F0(this, 1, tStream.tBuffer.GetText().pData);
            return 4;
        }
        if (tOut.nSize == 0)
        {
            sub_00000001413B03F0(this, 1, "Nothing to send for client hello");
            return 4;
        }
        tBuffers.nOut += tOut.nSize;
        bSentHello = true;
        return 1;
    }
    int nResult = sub_00000001413ABBB0(tBuffers);
    if (nResult == 1)
    {
        nState = 2;
        return 4;
    }
    if (nResult == 2)
    {
        nState = 0;
        if (hContext.nLower == 0 && hContext.nUpper == 0)
            sub_00000001413B03F0(this, 1, "schannel context not initialized");
        else if (sub_00000001413AE050()->pTable->QueryContextAttributesA(&hContext, 4, aStreamSizes))
            sub_00000001413B03F0(this, 1, "schannel error reading SECPKG_ATTR_STREAM_SIZES");
        return 0;
    }
    return 1;
}
