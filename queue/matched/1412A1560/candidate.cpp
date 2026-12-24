#include <new>
// Parses a duration such as "2w 3d 04:05:06" into seconds: weeks, days, hours, minutes and seconds.
struct View_140CBA580;

// The library's string stream: a stream with a virtual ios base over a buffer that reads from a string.
struct StreamBuffer
{
    ~StreamBuffer() {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;

    char* aPointers[6];                     // 0x08
};
struct StringBuffer_140CBA580 : StreamBuffer
{
    StringBuffer_140CBA580(const View_140CBA580& tView, unsigned nNewMode);   // 0x0000000140CBA580
    ~StringBuffer_140CBA580();   // 0x00000001402DD0C0
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD430

    char aText[0x28];                       // 0x38
    unsigned nMode;                         // 0x60
};
struct IosBase
{
    IosBase() : pBuffer(nullptr), nState(0) {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x00000001402D97C0

    void Init(StreamBuffer* p) { pBuffer = p; nState = p == nullptr; }

    StreamBuffer* pBuffer;                  // 0x08
    int nState;                             // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct InStream : virtual IosBase   // vtable 0x00000001416459C8
{
    explicit InStream(StreamBuffer* p) : nRead(0) { Init(p); }
    ~InStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD670

    unsigned long long nRead;               // 0x08
};
struct StringInStream : InStream   // vtable 0x00000001416D9760
{
    explicit StringInStream(const View_140CBA580& tText) : InStream(&tBuffer), tBuffer(tText, 8) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001410D83C0

    StringBuffer_140CBA580 tBuffer;         // 0x10
};

struct InStream_1412A1710
{
    int Peek();   // 0x00000001412A1710
};
struct IStream_1412A9420;
int sub_00000001412A9420(IStream_1412A9420* pStream);   // 0x00000001412A9420
struct IStream_1412A1C60;
IStream_1412A1C60& sub_00000001412A1C60(IStream_1412A1C60& tStream, int& nValue);   // 0x00000001412A1C60

inline int Peek(IStream_1412A1C60& tStream)
{
    return reinterpret_cast<InStream_1412A1710&>(tStream).Peek();
}
inline void Get(IStream_1412A1C60& tStream)
{
    sub_00000001412A9420(reinterpret_cast<IStream_1412A9420*>(&tStream));
}

// 0x00000001412A1560
void sub_00000001412A1560(const View_140CBA580* pText, int* pSeconds)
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
    IStream_1412A1C60& tIn = reinterpret_cast<IStream_1412A1C60&>(*pStream);
    sub_00000001412A1C60(tIn, nNumber);
    switch (Peek(tIn))
    {
    case 'w':
        Get(tIn);
        nWeeks = nNumber;
        if (Peek(tIn) == ' ')
            Get(tIn);
        sub_00000001412A1C60(tIn, nNumber);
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
        sub_00000001412A1C60(tIn, nClockHours);
        nHours = nClockHours;
        break;
    default:
        nHours = nNumber;
        break;
    }
    if (Peek(tIn) == ':')
        Get(tIn);
    IStream_1412A1C60& tRest = sub_00000001412A1C60(tIn, nMinutes);
    if (Peek(tRest) == ':')
        Get(tRest);
    sub_00000001412A1C60(tRest, nSeconds);
    *pSeconds = (((nWeeks * 7 + nDays) * 24 + nHours) * 60 + nMinutes) * 60 + nSeconds;
    pStream->~StringInStream();
}
