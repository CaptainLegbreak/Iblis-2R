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

// blz::string: 24 bytes of header, then a 16-byte inline buffer.
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
    explicit String(int) { pData = aBuffer; nSize = 0; pData[0] = 0; nCapacity = 0x800000000000000Full; }   // an empty text, its capacity set last
    String(const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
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
namespace
{
// The stream as a local. Its constructor stands in this file because the original's compiler knew which registers it leaves alone, and it
// is a wrapper's because the link dropped the hidden "most derived" argument of the stream's own.
struct TextStream
{
    StringInOutStream tStream;

    TextStream();
};
// 0x0000000140326780
__declspec(noinline) TextStream::TextStream() {}
}

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60
sub_0000000140326C60_Stream* sub_0000000140326CD0(sub_0000000140326C60_Stream* pThis, const char* pString);   // 0x0000000140326CD0
struct OutStream_140326880;
OutStream_140326880* sub_0000000140326880(OutStream_140326880* pStream, unsigned long long nValue);   // 0x0000000140326880
inline OutStream& operator<<(OutStream& tStream, const StringView& tText) { return *(OutStream*)sub_0000000140326C60((sub_0000000140326C60_Stream*)&tStream, tText.pData, tText.nSize); }
inline OutStream& operator<<(OutStream& tStream, const String& tText) { return *(OutStream*)sub_0000000140326C60((sub_0000000140326C60_Stream*)&tStream, tText.pData, tText.nSize); }
template <int N> inline OutStream& operator<<(OutStream& tStream, const char (&szText)[N]) { return *(OutStream*)sub_0000000140326C60((sub_0000000140326C60_Stream*)&tStream, szText, N - 1); }
template <class T> inline OutStream& operator<<(OutStream& tStream, T* const& szText) { return *(OutStream*)sub_0000000140326CD0((sub_0000000140326C60_Stream*)&tStream, szText); }
inline OutStream& operator<<(OutStream& tStream, unsigned long long nValue) { return *(OutStream*)sub_0000000140326880((OutStream_140326880*)&tStream, nValue); }
inline void* __cdecl operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct Object_14143B1B0;
void sub_000000014143B1B0(Object_14143B1B0* pThis);   // 0x000000014143B1B0
// What a certificate says.
struct Certificate_14143E820
{
    String tFirst;                          // 0x00
    String tSecond;                         // 0x28
    String tName;                           // 0x50
    void* p78;                              // 0x78
    void* p80; void* p88;                   // 0x80
    void* p90; void* p98;                   // 0x90
    void* pA0; void* pA8;                   // 0xA0
    void* pB0; void* pB8;                   // 0xB0
    void* pC0;                              // 0xC0

    __forceinline Certificate_14143E820() : tFirst(0), tSecond(0), tName(0), p78(nullptr), p80(nullptr), p88(nullptr), p90(nullptr), p98(nullptr), pA0(nullptr), pA8(nullptr), pB0(nullptr), pB8(nullptr), pC0(nullptr) {}
};
struct Info_14143E820
{
    union { Certificate_14143E820 tData; };

    __forceinline Info_14143E820() { new (&tData) Certificate_14143E820(); }
    __forceinline ~Info_14143E820() { sub_000000014143B1B0((Object_14143B1B0*)&tData); }
};


void sub_000000014143D940(void* pUnused, void* pChain, Certificate_14143E820* pInfo);   // 0x000000014143D940
// Builds the text that says why a certificate was not accepted; what printed it is compiled out.
// 0x000000014143E820
void sub_000000014143E820(void* pThis, void* pChain, int nErrors)
{
    Info_14143E820 tInfo;
    // non-original: the callee does not read its first argument, so the link dropped it; this value is already in the register
    sub_000000014143D940((void*)0x800000000000000Full, pChain, &tInfo.tData);
    TextStream tText_;
    StringInOutStream& tStream = tText_.tStream;
    tStream << "Certificate Verification Failed On Certificate '" << tInfo.tData.tName << "' With ";
    if (nErrors & 2)
        tStream << "Time Invalid";
    else if (nErrors & 1)
        tStream << "Signature Invalid";
    else
        tStream << "Unhandled Error";
    String tText = tStream.tBuffer.GetText();
}
