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
    explicit String(int) { pData = aBuffer; nSize = 0; pData[0] = 0; nCapacity = 0x800000000000000Full; }   // an empty text, its capacity set last
    String(const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    template <int N> __forceinline String(const char (&szText)[N]) { sub_000000014005CDA0((String_140035890*)this, szText, N - 1); }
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
struct Steam_141100EA0
{
    char pad00[0x80];
    void** (*pfnContextInit)(void* pContextData);   // 0x80
};
struct sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20
// iblis: differs the Steam client table, seen here through its context-init entry at +0x80
extern char g_000000014198BDE8[];   // 0x000000014198BDE8
struct Context_140145EC0;
extern Context_140145EC0 g_000000014198BDF8;   // 0x000000014198BDF8
// iblis: differs others name the fields of the context
__forceinline void** SteamContext()
{
    if ((*(Steam_141100EA0**)&g_0000000141F40E20))
    {
        void** (*pfnContextInit)(void* pContextData) = (*(Steam_141100EA0**)&g_0000000141F40E20)->pfnContextInit;
        return pfnContextInit(g_000000014198BDE8);
    }
    return ((void**)&g_000000014198BDF8);
}
struct String_140095090;
struct Map_140095090;
struct String_140CA9E50;
String_140095090* sub_0000000140095090(Map_140095090* pMap, const String_140CA9E50* pKey);   // 0x0000000140095090
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs most callers use this name; one names it as its own type's assignment
struct Text_141100EA0
{
    __forceinline Text_141100EA0& operator=(const StringView& t) { sub_0000000140069E00(this, t.pData, t.nSize); return *this; }
};
struct Map_141100EA0
{
    void* p;

    __forceinline Text_141100EA0& operator[](const String& tKey) { return *(Text_141100EA0*)sub_0000000140095090((Map_140095090*)this, (const String_140CA9E50*)&tKey); }
};
struct ICallable_141100EA0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Call(const int& nError, const StringView& tToken);
};
// Bit 0 set: the slot holds a pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Callback_141100EA0
{
    unsigned long long nValue;

    __forceinline void operator()(int nError, const StringView& tToken) const { Get()->Call(nError, tToken); }
    __forceinline bool Empty() const { return Get() == nullptr; }
    __forceinline ICallable_141100EA0* Get() const { return (*(const unsigned char*)&nValue & 1) ? (ICallable_141100EA0*)(nValue & ~1ull) : (ICallable_141100EA0*)this; }
};
struct Tokens_141100EA0
{
    char pad000[0x150];
    Map_141100EA0 tMap;                             // 0x150

    void sub_0000000141100EA0(const int& nError, const StringView& tToken, const Callback_141100EA0& tDone);
};
// Keeps a token that was asked for and tells whoever asked.
// 0x0000000141100EA0
void Tokens_141100EA0::sub_0000000141100EA0(const int& nError, const StringView& tToken, const Callback_141100EA0& tDone)
{
    if (nError == 0)
    {
        *SteamContext() ? (void)0 : (void)(tMap[String("OSI")] = tToken);
        TextStream tText_;
        StringInOutStream& tStream = tText_.tStream;
        tStream << "Tassadar token stored: " << tToken;
    }
    if (!tDone.Empty())
        tDone(nError, tToken);
}
