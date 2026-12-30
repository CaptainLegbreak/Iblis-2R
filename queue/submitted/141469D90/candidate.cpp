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

struct Array_A2CEF0;
void sub_00000001409B9FE0(Array_A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x00000001409B9FE0

// blz::wstring: 24 bytes of header, then a 16-byte inline buffer.
class String
{
public:
    String() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { pData[0] = 0; }
    __forceinline String(const wchar_t* pText, unsigned long long nLength) { sub_00000001409B9FE0(reinterpret_cast<Array_A2CEF0*>(this), pText, nLength); }
    ~String()
    {
        if ((long long)nCapacity >= 0)
        {
            wchar_t* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }

    wchar_t* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10, top bit set: inline storage
    wchar_t aBuffer[16];               // 0x18
};
inline void* operator new(unsigned long long, void* p) noexcept { return p; }
// Copied in, non-original: the body of 0x000000014146A050 with the classes it needs. The original's link step knew which registers
// that function leaves alone. The function below uses the same classes from outside, or the compiler keeps their destructors as calls.
// The library's string stream: a stream with a virtual ios base over a buffer that writes into a string.
struct StreamBuffer_14146A050   // vtable 0x00000001417262D8
{
    StreamBuffer_14146A050() : pGetStart(nullptr), pGet(nullptr), pGetEnd(nullptr), pPutStart(nullptr), pPut(nullptr), pPutEnd(nullptr) {}
    ~StreamBuffer_14146A050() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x00000001413B00E0

    wchar_t* pGetStart;    // 0x08
    wchar_t* pGet;         // 0x10
    wchar_t* pGetEnd;      // 0x18
    wchar_t* pPutStart;    // 0x20
    wchar_t* pPut;         // 0x28
    wchar_t* pPutEnd;      // 0x30
};
struct StringBuffer_14146A050 : StreamBuffer_14146A050   // vtable 0x0000000141726340
{
    explicit StringBuffer_14146A050(int nOpenMode) : nMode(nOpenMode) {}
    __forceinline ~StringBuffer_14146A050() { Commit(); }
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001413B0030

    __forceinline void Commit()
    {
        const unsigned long long nLength = pPut - pPutStart;
        if (nLength > tText.nSize)
        {
            tText.pData[nLength] = 0;
            tText.nSize = nLength;
        }
    }
    __forceinline String GetText()
    {
        Commit();
        return String(tText.pData, tText.nSize);
    }

    String tText;   // 0x38
    int nMode;      // 0x70
};
struct IosBase_14146A050
{
    IosBase_14146A050() : pBuffer(nullptr), nState(0) {}
    ~IosBase_14146A050() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x00000001402D97C0

    void Init(StreamBuffer_14146A050* p) { pBuffer = p; nState = p == nullptr; }

    StreamBuffer_14146A050* pBuffer;   // 0x08
    int nState;              // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct OutStream_14146A050 : virtual IosBase_14146A050   // vtable 0x0000000141645B18
{
    explicit OutStream_14146A050(StreamBuffer_14146A050* p) { Init(p); }
    ~OutStream_14146A050() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD600
};


struct InStream_14146A050 : virtual IosBase_14146A050   // vtable 0x00000001416459C8
{
    explicit InStream_14146A050(StreamBuffer_14146A050* p) : nRead(0) { Init(p); }
    ~InStream_14146A050() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD670

    unsigned long long nRead;               // 0x08
};
struct InOutStream_14146A050 : InStream_14146A050, OutStream_14146A050   // vtable 0x0000000141645A58
{
    explicit InOutStream_14146A050(StreamBuffer_14146A050* p) : InStream_14146A050(p), OutStream_14146A050(p) {}
    ~InOutStream_14146A050() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD560
};
// The stream that reads and writes its text.
struct StringInOutStream_14146A050 : InOutStream_14146A050   // vtable 0x0000000141732400
{
    __forceinline StringInOutStream_14146A050() : InOutStream_14146A050(&tBuffer), tBuffer(0x18) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014146A160

    StringBuffer_14146A050 tBuffer;                   // 0x18
};
namespace
{
struct WideTextStream_14146A050
{
    StringInOutStream_14146A050 tStream;

    WideTextStream_14146A050();
};
// 0x000000014146A050
__declspec(noinline) WideTextStream_14146A050::WideTextStream_14146A050() {}
}
// The library's string stream: a stream with a virtual ios base over a buffer that writes into a string.
struct StreamBuffer   // vtable 0x00000001417262D8
{
    StreamBuffer() : pGetStart(nullptr), pGet(nullptr), pGetEnd(nullptr), pPutStart(nullptr), pPut(nullptr), pPutEnd(nullptr) {}
    ~StreamBuffer() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x00000001413B00E0

    wchar_t* pGetStart;    // 0x08
    wchar_t* pGet;         // 0x10
    wchar_t* pGetEnd;      // 0x18
    wchar_t* pPutStart;    // 0x20
    wchar_t* pPut;         // 0x28
    wchar_t* pPutEnd;      // 0x30
};
struct StringBuffer : StreamBuffer   // vtable 0x0000000141726340
{
    explicit StringBuffer(int nOpenMode) : nMode(nOpenMode) {}
    __forceinline ~StringBuffer() { Commit(); }
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001413B0030

    __forceinline void Commit()
    {
        const unsigned long long nLength = pPut - pPutStart;
        if (nLength > tText.nSize)
        {
            tText.pData[nLength] = 0;
            tText.nSize = nLength;
        }
    }
    __forceinline String GetText()
    {
        Commit();
        return String(tText.pData, tText.nSize);
    }

    String tText;   // 0x38
    int nMode;      // 0x70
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
struct StringInOutStream : InOutStream   // vtable 0x0000000141732400
{
    __forceinline StringInOutStream() : InOutStream(&tBuffer), tBuffer(0x18) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014146A160

    StringBuffer tBuffer;                   // 0x18
};
// The stream as a local.
struct WideTextStream
{
    StringInOutStream tStream;
};
// The buffer's functions that take text.
struct Writer_141469D90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual long long Write(const wchar_t* pText, long long nCount);
};
__forceinline OutStream& operator<<(OutStream& tStream, const String& t)
{
    const long long nCount = t.nSize;
    if (nCount > 0)
    {
        const int nState = tStream.nState;
        if (!nState)
        {
            if (reinterpret_cast<Writer_141469D90*>(tStream.pBuffer)->Write(t.pData, nCount) != nCount)
                tStream.nState |= 1;
        }
        else
            tStream.nState = nState | 1;
    }
    return tStream;
}
// A text that goes between two others.
struct Separator_141469D90 : String
{
    String sub_0000000141469D90(const String& tBefore, const String& tAfter) const;
};

// Puts two texts together, with this one between them when there is a first.
// 0x0000000141469D90
String Separator_141469D90::sub_0000000141469D90(const String& tBefore, const String& tAfter) const
{
    alignas(16) char aStream[sizeof(WideTextStream)];
    WideTextStream& t = *reinterpret_cast<WideTextStream*>(aStream);
    new (aStream) WideTextStream_14146A050;
    OutStream& tOut = t.tStream;
    if (tBefore.nSize)
        tOut << tBefore << *this;
    tOut << tAfter;
    String tResult(t.tStream.tBuffer.GetText());
    t.~WideTextStream();
    return tResult;
}
