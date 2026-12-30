// iblis: std:c++17
#include <new>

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
struct String
{
    String() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000Full; pData[0] = 0; }
    String(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    String(const String& t);
    __forceinline void SetSize(unsigned long long n) { pData[n] = 0; nSize = n; }
    __forceinline void SetSize2(const unsigned long long& n) { pData[n] = 0; nSize = n; }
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

    __forceinline unsigned long long GetLength() const { return pPut - pPutStart; }
    __forceinline void Sync()
    {
        const unsigned long long n = GetLength();
        if (n > tText.nSize)
        {
            tText.pData[n] = 0;
            tText.nSize = n;
        }
    }
    const char* GetCString()
    {
        const unsigned long long nLength = pPut - pPutStart;
        if (nLength > tText.nSize)
        {
            tText.pData[nLength] = 0;
            tText.nSize = nLength;
        }
        return tText.pData;
    }
    String GetText()
    {
        const unsigned long long nLength = pPut - pPutStart;
        if (nLength > tText.nSize)
            tText.SetSize(nLength);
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
extern const char g_0000000141645B18[];   // 0x0000000141645B18
struct __declspec(novtable) OutStream : virtual IosBase   // vtable 0x0000000141645B18
{
    explicit OutStream(StreamBuffer* p) { Init(p); }
    // As the compiler writes it: back to this class's own table.
    __forceinline ~OutStream() { *(const void**)static_cast<IosBase*>(this) = g_0000000141645B18; }
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001402DD600
};
extern const char g_00000001416A5050[];   // 0x00000001416A5050
struct __declspec(novtable) StringStream : OutStream   // vtable 0x00000001416A5050
{
    // The stream's own vtable, which __declspec(novtable) leaves out here: the original stores it in the constructor only.
    __forceinline StringStream() : OutStream(&tBuffer), tBuffer(SetVtable()) {}
    __forceinline int SetVtable()
    {
        *(const void**)static_cast<IosBase*>(this) = g_00000001416A5050;
        return 0x10;
    }
    ~StringStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140C04BB0

    StringBuffer tBuffer;   // 0x08
};
struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770
inline OutStream& operator<<(OutStream& tStream, const String& tText)
{
    return *(OutStream*)sub_00000001402DD770((sub_00000001402DD770_Stream*)&tStream, tText.pData, tText.nSize);
}

struct Stream_141064240;
Stream_141064240* sub_00000001410641F0(Stream_141064240* pStream);   // 0x00000001410641F0
template <unsigned long long N>
inline OutStream& operator<<(OutStream& tStream, const char (&szText)[N])
{
    return *(OutStream*)sub_00000001402DD770((sub_00000001402DD770_Stream*)&tStream, szText, N - 1);
}
struct Names_141480AB0;
struct Sampling_141480C00;
String sub_0000000141480AB0(const Names_141480AB0* pNames);   // 0x0000000141480AB0
// iblis: differs the string class goes by another name in this unit
String sub_0000000141480C00(const Sampling_141480C00* pSampling);   // 0x0000000141480C00
// iblis: differs the string class goes by another name in this unit, and its result is a value here
struct NodeBase
{
    NodeBase* pParent;                          // 0x00
    NodeBase* pLeft;                            // 0x08
    NodeBase* pRight;                           // 0x10
    unsigned char nColor;                       // 0x18
};
// The next node in order.
__forceinline const NodeBase* Next(const NodeBase* p)
{
    if (p->pRight)
    {
        p = p->pRight;
        while (p->pLeft)
            p = p->pLeft;
    }
    else
    {
        const NodeBase* pUp = p->pParent;
        while (p == pUp->pRight)
        {
            p = pUp;
            pUp = pUp->pParent;
        }
        if (p->pRight != pUp)
            p = pUp;
    }
    return p;
}
template <class T>
struct Map
{
    struct Node : NodeBase { T t; };            // 0x20
    struct Iterator
    {
        const NodeBase* p;

        __forceinline const T& operator*() const { return static_cast<const Node*>(p)->t; }
        __forceinline Iterator& operator++() { p = Next(p); return *this; }
        __forceinline bool operator!=(const Iterator& t) const { return p != t.p; }
    };
    NodeBase tEnd;                              // 0x00  its parent is the root, its left the first
    unsigned long long nCount;                  // 0x20

    __forceinline Iterator begin() const { return Iterator{ tEnd.pLeft }; }
    __forceinline Iterator end() const { return Iterator{ &tEnd }; }
};
// Samplings by an entry's two names.
struct SamplingNode
{
    char aNames[0x50];                          // 0x00
    char aSampling[8];                          // 0x50
};
__forceinline String NamesText(const SamplingNode& t) { return sub_0000000141480AB0(reinterpret_cast<const Names_141480AB0*>(t.aNames)); }
__forceinline String SamplingText(const SamplingNode& t) { return sub_0000000141480C00(reinterpret_cast<const Sampling_141480C00*>(t.aSampling)); }
__forceinline void EndLine(OutStream& t) { sub_00000001410641F0((Stream_141064240*)&t); }
__forceinline void Write(OutStream& tStream, const SamplingNode& t) { EndLine(tStream << NamesText(t) << ", " << SamplingText(t)); }
__forceinline void Write2(OutStream& tStream, const SamplingNode& t)
{
    const String tNames(NamesText(t));
    OutStream& tOut = tStream << tNames << ", ";
    const String tText(SamplingText(t));
    EndLine(tOut << tText);
}
__forceinline const Names_141480AB0* NamesOf(const NodeBase* p) { return reinterpret_cast<const Names_141480AB0*>(static_cast<const Map<SamplingNode>::Node*>(p)->t.aNames); }
__forceinline const Sampling_141480C00* SamplingOf(const NodeBase* p) { return reinterpret_cast<const Sampling_141480C00*>(static_cast<const Map<SamplingNode>::Node*>(p)->t.aSampling); }
__forceinline String TextOf(StringStream& t) { return t.tBuffer.GetText(); }
__forceinline String TextOf(StringStream* t) { return t->tBuffer.GetText(); }
__forceinline String TextOf2(StringBuffer& t) { return t.GetText(); }
__forceinline String TextOf3(OutStream& t) { return static_cast<StringBuffer*>(t.pBuffer)->GetText(); }
// Writes every entry and its sampling, a line for each.
// 0x0000000141480DB0
String sub_0000000141480DB0(const Map<SamplingNode>& tSamplings)
{
    StringStream tStream;
    for (Map<SamplingNode>::Iterator it = tSamplings.begin(); it != tSamplings.end(); ++it)
        EndLine(tStream << sub_0000000141480AB0(reinterpret_cast<const Names_141480AB0*>((*it).aNames)) << ", " << sub_0000000141480C00(reinterpret_cast<const Sampling_141480C00*>((*it).aSampling)));
    return TextOf(&tStream);
}
