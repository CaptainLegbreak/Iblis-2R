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
struct Message_0000000141227730
{
    const void* const* pVtbl;               // 0x00
    char pad08[0x28];                       // 0x08

    __forceinline ~Message_0000000141227730() { (*reinterpret_cast<void* (*const*)(Message_0000000141227730*, unsigned int)>(pVtbl))(this, 0); }
};
struct Vector_141128310
{
    Message_0000000141227730* pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Vector_141128310() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    __forceinline ~Vector_141128310()
    {
        Message_0000000141227730* pItems = pData;
        Message_0000000141227730* pEnd = &pItems[nSize];
        for (Message_0000000141227730* p = pItems; p != pEnd; ++p)
            p->~Message_0000000141227730();
        if (!bNotOwned)
            sub_0000000140BB4BD0()->Free(pItems);
    }
    static __forceinline void Destroy(Message_0000000141227730* pItems, unsigned long long n, unsigned long long b)
    {
        for (Message_0000000141227730* p = pItems, *pEnd = pItems + n; p != pEnd; ++p) p->~Message_0000000141227730();
        if (!b) sub_0000000140BB4BD0()->Free(pItems);
    }
    // non-original: the link saw what these four calls touch, so the optimiser kept values across them; noalias says the same
    __declspec(noalias) void PushBack(const Message_0000000141227730& tValue);   // 0x0000000141128310
};
struct Messages_141127A40
{
    char pad00[0x18];
    Message_0000000141227730** ppItems;     // 0x18
    int nSize;                              // 0x20
};
struct Function_141127A40
{
    unsigned long long nValue;

    __declspec(noalias) Function_141127A40& operator=(Function_141127A40&& tOther);   // 0x00000001407D6AF0
};
bool sub_0000000141146130(const Message_0000000141227730* pMessage, OutStream* pStream);   // 0x0000000141146130
bool sub_0000000141134500(Message_0000000141227730* pMessage, const char* pData, unsigned long long nSize);   // 0x0000000141134500
bool sub_00000001411276C0(int nId, StringInOutStream* pStream, int nTimeout);   // 0x00000001411276C0
// Sends a set of messages and waits for the answers.
struct Sender_141127A40
{
    char pad00[0x20];
    int nId;                                // 0x20
    Function_141127A40 tDone;              // 0x28
    char pad30[0x50 - 0x30];
    int nTimeout;                           // 0x50
    unsigned int nTotal;                    // 0x54
    int nSent;                              // 0x58

    void sub_0000000141127A40(int nConnection, void* pUnused, const Messages_141127A40& tMessages, Function_141127A40&& tCallback);
    __declspec(noalias) void sub_0000000141127CB0(Vector_141128310& tMessages);   // 0x0000000141127CB0
};
struct Setting_141127990;
__declspec(noalias) void sub_0000000141127990(Setting_141127990* pSetting);   // 0x0000000141127990
__forceinline bool Read(Message_0000000141227730* pMessage, StringInOutStream& tStream)
{
    String tText = tStream.tBuffer.GetText();
    return sub_0000000141134500(pMessage, tText.pData, tText.nSize);
}
// 0x0000000141127A40
void Sender_141127A40::sub_0000000141127A40(int nConnection, void* pUnused, const Messages_141127A40& tMessages, Function_141127A40&& tCallback)
{
    nId = nConnection;
    nTimeout = 10;
    tDone = static_cast<Function_141127A40&&>(tCallback);
    nSent = 0;
    nTotal = tMessages.nSize;
    Vector_141128310 tFailed;
    for (unsigned int n = 0; n < nTotal; ++n)
    {
        Message_0000000141227730* pMessage = tMessages.ppItems[(int)n];
        TextStream tText_;
        StringInOutStream& tStream = tText_.tStream;
        if (sub_0000000141146130(pMessage, &tStream) && Read(pMessage, tStream))
        {
            if (sub_00000001411276C0(nId, &tStream, nTimeout))
                ++nSent;
        }
        else
            tFailed.PushBack(*pMessage);
    }
    if (tFailed.nSize)
        sub_0000000141127CB0(tFailed);
    else
        sub_0000000141127990((Setting_141127990*)this);
}
