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
struct Message_00000001411A2EC0
{
    const void* const* pVtbl;               // 0x00
    char pad08[0x28];                       // 0x08

    __forceinline ~Message_00000001411A2EC0() { (*reinterpret_cast<void* (*const*)(Message_00000001411A2EC0*, unsigned int)>(pVtbl))(this, 0); }
};
struct Vector_1410A3BE0
{
    Message_00000001411A2EC0* pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Vector_1410A3BE0() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    __forceinline ~Vector_1410A3BE0()
    {
        Message_00000001411A2EC0* pItems = pData;
        Message_00000001411A2EC0* pEnd = &pItems[nSize];
        for (Message_00000001411A2EC0* p = pItems; p != pEnd; ++p)
            p->~Message_00000001411A2EC0();
        if (!bNotOwned)
            sub_0000000140B3AC60()->Free(pItems);
    }
    static __forceinline void Destroy(Message_00000001411A2EC0* pItems, unsigned long long n, unsigned long long b)
    {
        for (Message_00000001411A2EC0* p = pItems, *pEnd = pItems + n; p != pEnd; ++p) p->~Message_00000001411A2EC0();
        if (!b) sub_0000000140B3AC60()->Free(pItems);
    }
    // non-original: the link saw what these four calls touch, so the optimiser kept values across them; noalias says the same
    __declspec(noalias) void PushBack(const Message_00000001411A2EC0& tValue);   // 0x00000001410A3BE0
};
struct Messages_1410A3310
{
    char pad00[0x18];
    Message_00000001411A2EC0** ppItems;     // 0x18
    int nSize;                              // 0x20
};
struct Function_1410A3310
{
    unsigned long long nValue;

    __declspec(noalias) Function_1410A3310& operator=(Function_1410A3310&& tOther);   // 0x00000001407659D0
};
bool sub_00000001410C1AF0(const Message_00000001411A2EC0* pMessage, OutStream* pStream);   // 0x00000001410C1AF0
bool sub_00000001410AFEC0(Message_00000001411A2EC0* pMessage, const char* pData, unsigned long long nSize);   // 0x00000001410AFEC0
bool sub_00000001410A2F90(int nId, StringInOutStream* pStream, int nTimeout);   // 0x00000001410A2F90
// Sends a set of messages and waits for the answers.
struct Sender_1410A3310
{
    char pad00[0x20];
    int nId;                                // 0x20
    Function_1410A3310 tDone;              // 0x28
    char pad30[0x50 - 0x30];
    int nTimeout;                           // 0x50
    unsigned int nTotal;                    // 0x54
    int nSent;                              // 0x58

    void sub_00000001410A3310(int nConnection, void* pUnused, const Messages_1410A3310& tMessages, Function_1410A3310&& tCallback);
    __declspec(noalias) void sub_00000001410A3580(Vector_1410A3BE0& tMessages);   // 0x00000001410A3580
};
struct Setting_1410A3260;
__declspec(noalias) void sub_00000001410A3260(Setting_1410A3260* pSetting);   // 0x00000001410A3260
__forceinline bool Read(Message_00000001411A2EC0* pMessage, StringInOutStream& tStream)
{
    String tText = tStream.tBuffer.GetText();
    return sub_00000001410AFEC0(pMessage, tText.pData, tText.nSize);
}
// 0x00000001410A3310
void Sender_1410A3310::sub_00000001410A3310(int nConnection, void* pUnused, const Messages_1410A3310& tMessages, Function_1410A3310&& tCallback)
{
    nId = nConnection;
    nTimeout = 10;
    tDone = static_cast<Function_1410A3310&&>(tCallback);
    nSent = 0;
    nTotal = tMessages.nSize;
    Vector_1410A3BE0 tFailed;
    for (unsigned int n = 0; n < nTotal; ++n)
    {
        Message_00000001411A2EC0* pMessage = tMessages.ppItems[(int)n];
        TextStream tText_;
        StringInOutStream& tStream = tText_.tStream;
        if (sub_00000001410C1AF0(pMessage, &tStream) && Read(pMessage, tStream))
        {
            if (sub_00000001410A2F90(nId, &tStream, nTimeout))
                ++nSent;
        }
        else
            tFailed.PushBack(*pMessage);
    }
    if (tFailed.nSize)
        sub_00000001410A3580(tFailed);
    else
        sub_00000001410A3260((Setting_1410A3260*)this);
}
