#include <new>
// Parses a duration such as "2w 3d 04:05:06" into seconds: weeks, days, hours, minutes and seconds.
struct View_140D3D990;

// The library's string stream: a stream with a virtual ios base over a buffer that reads from a string.
struct StreamBuffer
{
    ~StreamBuffer() {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;

    char* aPointers[6];                     // 0x08
};
struct StringBuffer_140D3D990 : StreamBuffer
{
    StringBuffer_140D3D990(const View_140D3D990& tView, unsigned nNewMode);   // 0x0000000140D3D990
    ~StringBuffer_140D3D990();   // 0x00000001403265B0
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326920

    char aText[0x28];                       // 0x38
    unsigned nMode;                         // 0x60
};
struct IosBase
{
    IosBase() : pBuffer(nullptr), nState(0) {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x0000000140322CB0

    void Init(StreamBuffer* p) { pBuffer = p; nState = p == nullptr; }

    StreamBuffer* pBuffer;                  // 0x08
    int nState;                             // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct InStream : virtual IosBase   // vtable 0x0000000141732030
{
    explicit InStream(StreamBuffer* p) : nRead(0) { Init(p); }
    ~InStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326B60

    unsigned long long nRead;               // 0x08
};
struct StringInStream : InStream   // vtable 0x00000001417C6D48
{
    explicit StringInStream(const View_140D3D990& tText) : InStream(&tBuffer), tBuffer(tText, 8) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014115CA80

    StringBuffer_140D3D990 tBuffer;         // 0x10
};

struct InStream_141327CC0
{
    int Peek();   // 0x0000000141327CC0
};
struct IStream_14132F9D0;
int sub_000000014132F9D0(IStream_14132F9D0* pStream);   // 0x000000014132F9D0
struct IStream_141328210;
IStream_141328210& sub_0000000141328210(IStream_141328210& tStream, int& nValue);   // 0x0000000141328210

inline int Peek(IStream_141328210& tStream)
{
    return reinterpret_cast<InStream_141327CC0&>(tStream).Peek();
}
inline void Get(IStream_141328210& tStream)
{
    sub_000000014132F9D0(reinterpret_cast<IStream_14132F9D0*>(&tStream));
}

// 0x0000000141327B10
void sub_0000000141327B10(const View_140D3D990* pText, int* pSeconds)
{
    // non-original: the stream is built in a buffer so that its destructor's last vtable store stays.
    alignas(8) char aStream[sizeof(StringInStream)];
    StringInStream* pStream = new (aStream) StringInStream(*pText);
    int nWeeks = 0;
    int nDays = 0;
    int nHours;
    int nNumber;
    int nClockHours = 0;
    int nMinutes = 0;
    int nSeconds = 0;
    IStream_141328210& tIn = reinterpret_cast<IStream_141328210&>(*pStream);
    sub_0000000141328210(tIn, nNumber);
    switch (Peek(tIn))
    {
    case 'w':
        Get(tIn);
        nWeeks = nNumber;
        if (Peek(tIn) == ' ')
            Get(tIn);
        sub_0000000141328210(tIn, nNumber);
        if (Peek(tIn) != 'd')
        {
            nHours = nNumber;
            break;
        }
    case 'd':
        Get(tIn);
        nDays = nNumber;
        if (Peek(tIn) == ' ')
            Get(tIn);
        sub_0000000141328210(tIn, nClockHours);
        nHours = nClockHours;
        break;
    default:
        nHours = nNumber;
        break;
    }
    if (Peek(tIn) == ':')
        Get(tIn);
    IStream_141328210& tRest = sub_0000000141328210(tIn, nMinutes);
    if (Peek(tRest) == ':')
        Get(tRest);
    sub_0000000141328210(tRest, nSeconds);
    *pSeconds = (((nWeeks * 7 + nDays) * 24 + nHours) * 60 + nMinutes) * 60 + nSeconds;
    pStream->~StringInStream();
}
