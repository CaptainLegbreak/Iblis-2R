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
struct Stream_141064240;
Stream_141064240* sub_0000000141064240(Stream_141064240* pStream, char nChar);   // 0x0000000141064240

__forceinline void WriteBase64(Stream_141064240* pStream, const unsigned char* pData, unsigned long long nSize)
{
    const char* szTable = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    while (nSize >= 3)
    {
        unsigned long long nValue = ((unsigned long long)pData[0] << 8 | pData[1]) << 8 | pData[2];
        sub_0000000141064240(pStream, szTable[nValue >> 18]);
        sub_0000000141064240(pStream, szTable[(nValue >> 12) & 0x3F]);
        sub_0000000141064240(pStream, szTable[(nValue >> 6) & 0x3F]);
        sub_0000000141064240(pStream, szTable[nValue & 0x3F]);
        pData += 3;
        nSize -= 3;
    }
    switch (nSize)
    {
    case 1:
    {
        unsigned long long nValue = (unsigned long long)pData[0] << 16;
        sub_0000000141064240(pStream, szTable[nValue >> 18]);
        sub_0000000141064240(pStream, szTable[(nValue >> 12) & 0x3F]);
        sub_0000000141064240(pStream, '=');
        sub_0000000141064240(pStream, '=');
        break;
    }
    case 2:
    {
        unsigned long long nValue = ((unsigned long long)pData[0] << 8 | pData[1]) << 8;
        sub_0000000141064240(pStream, szTable[nValue >> 18]);
        sub_0000000141064240(pStream, szTable[(nValue >> 12) & 0x3F]);
        sub_0000000141064240(pStream, szTable[(nValue >> 6) & 0x3F]);
        sub_0000000141064240(pStream, '=');
        break;
    }
    }
}
struct LocalStream
{
    StringStream tStream;
};
struct Digest_14131A870
{
    unsigned char aData[20];

    Digest_14131A870() {}
    Digest_14131A870(const Digest_14131A870& tOther);
};
Digest_14131A870 sub_0000000141442400(const char* pData, unsigned long long nSize);   // 0x0000000141442400
struct String_1400357E0;
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
__forceinline String& operator+(String&& t, const char* sz) { (&((String_1400357E0*)&t)->append((const char*)((void*)sz), 36)); return t; }
__forceinline Digest_14131A870 Sha1(const String& t) { return sub_0000000141442400(t.pData, t.nSize); }
// The answer to a web socket's key.
// 0x000000014131A870
String sub_000000014131A870(const StringView& tClientKey)
{
    String tKey(tClientKey.pData, tClientKey.nSize);
    ((String_1400357E0*)&tKey)->append((const char*)((void*)"258EAFA5-E914-47DA-95CA-C5AB0DC85B11"), 36);
    Digest_14131A870 tDigest = Sha1(tKey);
    LocalStream tLocal;
    StringStream& tStream = tLocal.tStream;
    WriteBase64((Stream_141064240*)&tStream, tDigest.aData, sizeof(tDigest.aData));
    return tStream.tBuffer.GetText();
}
