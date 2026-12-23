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
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
    __forceinline String(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    ~String()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    void MoveFrom(String& tOther);   // 0x0000000140088E90
    __forceinline void operator=(String&& tOther) { MoveFrom(tOther); }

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
struct LocalStream
{
    StringStream tStream;
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
// The original's atomic read: a plain one between two barriers.
__forceinline long long LoadAtomic(const long long* pValue)
{
    _ReadWriteBarrier();
    long long nValue = *pValue;
    _ReadWriteBarrier();
    return nValue;
}
// Something that knows the value of a setting.
struct ISource_1413425F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Print(const String& tName, OutStream& tStream, void* pContext);
};
// A queue in blocks of eight.
struct SourceQueue_1413425F0
{
    void* p00;                              // 0x00
    ISource_1413425F0*** pBlocks;          // 0x08
    unsigned long long nBlocks;             // 0x10
    unsigned long long nFirst;              // 0x18
    unsigned long long nSize;               // 0x20

    struct Iterator
    {
        SourceQueue_1413425F0* pQueue;
        unsigned long long n;

        __forceinline ISource_1413425F0*& operator*() const { return pQueue->pBlocks[(n >> 3) & (pQueue->nBlocks - 1)][n & 7]; }
    };
    __forceinline ISource_1413425F0*& Last() { Iterator it = {this, nFirst + (nSize - 1)}; return *it; }
};
struct Registries_1413425F0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    SourceQueue_1413425F0 tSources;        // 0x10

    __forceinline ISource_1413425F0* Current()
    {
        if (LoadAtomic((long long*)&g_0000000141EBD620))
            GetCurrentThreadId();
        return tSources.Last();
    }
    __forceinline bool Print(const String& tName, OutStream& tStream) { return Current()->Print(tName, tStream, nullptr); }
};
Registries_1413425F0* sub_000000014131BF80();   // 0x000000014131BF80
// iblis: differs the others pass a pointer that it does not read
// Where a stream stands, nothing when it failed.
struct Position_1413425F0
{
    long long nOffset;                      // 0x00
    long long nState;                       // 0x08

    __forceinline Position_1413425F0(long long n) : nOffset(n), nState(0) {}
    __forceinline operator long long() const { return nOffset; }
};
struct IBuffer_1413425F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Position_1413425F0 Seek(long long nOffset, int nFrom, int nMode);
};
__forceinline Position_1413425F0 Tell_1413425F0(OutStream& tStream)
{
    if (tStream.nState & 5)
        return -1;
    return ((IBuffer_1413425F0*)tStream.pBuffer)->Seek(0, 1, 0x10);
}
// Writes the value of a setting to a stream.
__forceinline bool PrintSetting_1413425F0(const String& tName, OutStream& tStream) { return sub_000000014131BF80()->Print(tName, tStream); }
String GetVersion_1413425F0();   // 0x0000000141378B80
// iblis: differs the same function, seen as one that returns the text by value
void sub_000000014131F7A0(void* pThis, const String& tText);   // 0x000000014131F7A0
// iblis: differs its definition takes a view, which is passed the same way
struct Service_1413425F0
{
    char pad00[0x48];
    String tName;                           // 0x48
    char pad70[0xB0 - 0x70];
    char tVersion[0x28];                    // 0xB0

    __forceinline void SetName(StringBuffer& tBuffer) { String tText = tBuffer.GetText(); tName.MoveFrom(tText); }
    __forceinline void SetVersion() { sub_000000014131F7A0(tVersion, GetVersion_1413425F0()); }
    void sub_00000001413425F0();
};
__forceinline void PrintNamed_1413425F0(const char* szName, unsigned long long nLength, OutStream& tStream) { String tName(szName, nLength); PrintSetting_1413425F0(tName, tStream); }
// 0x00000001413425F0
void Service_1413425F0::sub_00000001413425F0()
{
    LocalStream tLocal;
    StringStream& tStream = tLocal.tStream;
    PrintNamed_1413425F0("Service.Name", 12, tStream);
    if (Tell_1413425F0(tStream) > 0)
        SetName(tStream.tBuffer);
    SetVersion();
}
