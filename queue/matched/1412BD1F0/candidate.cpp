// iblis: std:c++17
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
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
    __forceinline String(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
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
struct LocalStream
{
    StringStream tStream;
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
// Something that knows the value of a setting.
struct ISource_1412BD1F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Print(const String& tName, OutStream& tStream, void* pContext);
};
// A queue in blocks of eight.
struct SourceQueue_1412BD1F0
{
    void* p00;                              // 0x00
    ISource_1412BD1F0*** pBlocks;          // 0x08
    unsigned long long nBlocks;             // 0x10
    unsigned long long nFirst;              // 0x18
    unsigned long long nSize;               // 0x20

    struct Iterator
    {
        SourceQueue_1412BD1F0* pQueue;
        unsigned long long n;

        __forceinline ISource_1412BD1F0*& operator*() const { return pQueue->pBlocks[(n >> 3) & (pQueue->nBlocks - 1)][n & 7]; }
    };
    __forceinline ISource_1412BD1F0*& Last() { Iterator it = {this, nFirst + (nSize - 1)}; return *it; }
};
struct Registries_1412BD1F0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    SourceQueue_1412BD1F0 tSources;        // 0x10

    __forceinline ISource_1412BD1F0* Current()
    {
        if (g_0000000141DCE268)
            GetCurrentThreadId();
        return tSources.Last();
    }
    __forceinline bool Print(const String& tName, OutStream& tStream) { return Current()->Print(tName, tStream, nullptr); }
};
Registries_1412BD1F0* sub_00000001412959D0();   // 0x00000001412959D0
// iblis: differs the others pass a pointer that it does not read
// Where a stream stands, nothing when it failed.
struct Position_1412BD1F0
{
    long long nOffset;                      // 0x00
    long long nState;                       // 0x08

    __forceinline Position_1412BD1F0(long long n) : nOffset(n), nState(0) {}
    __forceinline operator long long() const { return nOffset; }
};
struct IBuffer_1412BD1F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Position_1412BD1F0 Seek(long long nOffset, int nFrom, int nMode);
};
__forceinline Position_1412BD1F0 Tell_1412BD1F0(OutStream& tStream)
{
    if (tStream.nState & 5)
        return -1;
    return ((IBuffer_1412BD1F0*)tStream.pBuffer)->Seek(0, 1, 0x10);
}
// Writes the value of a setting to a stream.
__forceinline bool PrintSetting_1412BD1F0(const String& tName, OutStream& tStream) { return sub_00000001412959D0()->Print(tName, tStream); }
struct Sink_1412BD1F0
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x1A0 - 0xAC];
    StringView tSuffix;                     // 0x1A0

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
struct Owner_1412BD1F0
{
    void* p00;                              // 0x00
    Sink_1412BD1F0* pSink;                 // 0x08

    String sub_00000001412BD1F0();
};
extern const char g_0000000141631240[2];   // 0x0000000141631240
template <int N> __forceinline unsigned long long Length_1412BD1F0(const char (&szText)[N]) { return szText[0] ? N - 1 : 0; }
inline const StringView& Suffix_1412BD1F0(Sink_1412BD1F0* const& pSink)
{
    if (pSink && pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pSink->tSuffix;
}
// The name of the application and what a setting adds to it.
// 0x00000001412BD1F0
String Owner_1412BD1F0::sub_00000001412BD1F0()
{
    LocalStream tLocal;
    StringStream& tStream = tLocal.tStream;
    if (!PrintSetting_1412BD1F0(String("Application.Name", 16), tStream))
        tStream << "Unknown";
    tStream << StringView{g_0000000141631240, Length_1412BD1F0(g_0000000141631240)} << Suffix_1412BD1F0(pSink);
    return tStream.tBuffer.GetText();
}
