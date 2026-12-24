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
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
    explicit String(int) { pData = aBuffer; nSize = 0; pData[0] = 0; nCapacity = 0x800000000000000Full; }   // an empty text, its capacity set last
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
    ~IosBase() {}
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
struct addrinfo
{
    int nFlags;                             // 0x00
    int nFamily;                            // 0x04
    int nType;                              // 0x08
    int nProtocol;                          // 0x0C
    unsigned long long nAddress;            // 0x10
    char* szName;                           // 0x18
    void* pAddress;                         // 0x20
    addrinfo* pNext;                        // 0x28
};
extern "C" __declspec(dllimport) int __stdcall gethostname(char* szName, int nSize);
extern "C" __declspec(dllimport) int __stdcall getaddrinfo(const char* szNode, const char* szService, const addrinfo* pHints, addrinfo** ppResult);
extern "C" __declspec(dllimport) void __stdcall freeaddrinfo(addrinfo* pResult);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memcpy)
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs most callers use this name; one names it as its own type's assignment
extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
__forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
__forceinline void Assign(String& t, const char* sz) { sub_00000001400648B0(&t, sz, Length(sz)); }
struct OutStream_1410EB560;
OutStream_1410EB560* sub_00000001410AA3D0(OutStream_1410EB560* pStream, unsigned short nValue);   // 0x00000001410AA3D0
inline OutStream& operator<<(OutStream& tStream, unsigned short nValue) { return *(OutStream*)sub_00000001410AA3D0((OutStream_1410EB560*)&tStream, nValue); }
struct AddressList_1410EB560
{
    addrinfo* p;

    AddressList_1410EB560() : p(nullptr) {}
    ~AddressList_1410EB560() { if (p) freeaddrinfo(p); }
    addrinfo** Out() { if (p) freeaddrinfo(p); return &p; }
};
__forceinline int Resolve(const String& tHost, const String& tPort, AddressList_1410EB560& tResult)
{
    addrinfo** ppResult = tResult.Out();
    addrinfo tHints = {};
    tHints.nType = 1;
    tHints.nProtocol = 6;
    return getaddrinfo(tHost.pData, tPort.pData, &tHints, ppResult);
}
// A name to look up and what came of it.
struct Lookup_1410EB560
{
    void* p00;                              // 0x00
    String tHost;                           // 0x08
    unsigned short nPort;                   // 0x30
    char aAddress[0x82];                    // 0x32
    int nFamily;                            // 0xB4
    int nState;                             // 0xB8
    int nError;                             // 0xBC
};
struct Task_1410EB560
{
    Lookup_1410EB560* pLookup;

    void sub_00000001410EB560();
};
// Looks up the address of a host; without a name it is this machine's own.
// 0x00000001410EB560
void Task_1410EB560::sub_00000001410EB560()
{
    if (pLookup->tHost.nSize == 0)
    {
        char szName[256];
        gethostname(szName, sizeof(szName));
        Assign(pLookup->tHost, szName);
    }
    AddressList_1410EB560 tResult;
    TextStream tText_;
    StringInOutStream& tStream = tText_.tStream;
    tStream << pLookup->nPort;
    int nError;
    {
        nError = Resolve(pLookup->tHost, tStream.tBuffer.GetText(), tResult);
    }
    if (nError)
    {
        pLookup->nState = 2;
        pLookup->nError = nError;
        return;
    }
    for (addrinfo* p = tResult.p; p;)
    {
        if (p->nFamily == 2)
        {
            memcpy(pLookup->aAddress, p->pAddress, 0x10);
            pLookup->nFamily = 1;
            pLookup->nState = 1;
            return;
        }
        if (p->nFamily == 23)
        {
            memcpy(pLookup->aAddress, p->pAddress, 0x1C);
            pLookup->nFamily = 2;
            pLookup->nState = 1;
            return;
        }
    }
    pLookup->nState = 2;
}
