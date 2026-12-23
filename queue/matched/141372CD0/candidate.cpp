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
#include <new>
extern "C" long _InterlockedExchangeAdd(volatile long*, long);
extern "C" long _InterlockedCompareExchange(volatile long*, long, long);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct __declspec(novtable) Counts
{
    __forceinline Counts() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};
// Takes a reference only while the object is still alive.
inline bool TryAddRef(Counts* pCounts)
{
    _ReadWriteBarrier();
    long nCount = pCounts->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pCounts->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}
template <class T> struct Shared
{
    T* pObject;                             // 0x00
    Counts* pCounts;                        // 0x08

    Shared() : pObject(nullptr), pCounts(nullptr) {}
    Shared(T* p, Counts* c) : pObject(p), pCounts(c) {}
    Shared(const Shared& tOther) : pObject(tOther.pObject), pCounts(tOther.pCounts)
    {
        if (pCounts && !TryAddRef(pCounts))
            pObject = nullptr;
    }
    Shared(Shared&& tOther) : pObject(tOther.pObject), pCounts(tOther.pCounts)
    {
        tOther.pObject = nullptr;
        tOther.pCounts = nullptr;
    }
    __forceinline ~Shared()
    {
        if (pCounts && _InterlockedExchangeAdd(&pCounts->nUses, -1) == 1)
        {
            pCounts->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCounts->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCounts->DeleteThis();
        }
    }
};

// ICU: a view of UTF-8 text.
struct StringPiece
{
    const char* pText;                      // 0x00
    int nLength;                            // 0x08

    StringPiece(const String& tText) : pText(tText.pData), nLength((int)tText.nSize) {}
};
extern char g_00000001416EC0E8[];   // 0x00000001416EC0E8
typedef void (*FreeFn140AF0C60)(void* pContext, void* pMemory);
extern FreeFn140AF0C60 g_0000000141F68458;   // 0x0000000141F68458
extern void* g_0000000141F68450;   // 0x0000000141F68450
extern "C" void __cdecl free(void* pMemory);   // 0x000000014157AA04
// iblis: differs a few files declare it without its argument
inline void uprv_free(void* pMemory)
{
    if (pMemory != g_00000001416EC0E8)
    {
        if (g_0000000141F68458)
            g_0000000141F68458(g_0000000141F68450, pMemory);
        else
            free(pMemory);
    }
}
// ICU: UTF-16 text, its array counted when it is on the heap.
struct UnicodeString
{
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x0000000140AC13F0
    ~UnicodeString() { if ((nFlags & 4) && _InterlockedExchangeAdd((volatile long*)(pArray - 2), -1) == 1) uprv_free((int*)pArray - 1); }

    short nFlags;                           // 0x08
    int nLength;                            // 0x0C
    int nCapacity;                          // 0x10
    wchar_t* pArray;                        // 0x18
    char aRest[0x40 - 0x20];
};
struct RegexPattern;
struct ParseError
{
    char aData[0x48];
};
struct StaticSets
{
    char pad000[0x5D8];
    void* pEmptyText;                       // 0x5D8
};
struct Root_140ADC960;
extern Root_140ADC960* g_0000000141DEB098;   // 0x0000000141DEB098
RegexPattern* sub_0000000140ADC3B0(const UnicodeString& tText, unsigned int nFlags, ParseError& tWhere, int& nError);   // 0x0000000140ADC3B0
UnicodeString sub_0000000140AC1A60(StringPiece tText);   // 0x0000000140AC1A60
// ICU: matches text against a pattern.
struct RegexMatcher
{
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x0000000140AC3BE0

    const RegexPattern* pPattern;           // 0x08
    RegexPattern* pOwned;                   // 0x10
    char aRest[0x148 - 0x18];

    RegexMatcher(const UnicodeString& tText, unsigned int nFlags, int& nError)
    {
        sub_0000000140AC3D60(nError);
        if (nError > 0)
            return;
        ParseError tWhere;
        pOwned = sub_0000000140ADC3B0(tText, nFlags, tWhere, nError);
        if (nError > 0)
            return;
        StaticSets* pSets = (StaticSets*)g_0000000141DEB098;
        pPattern = pOwned;
        sub_0000000140AC3E50(pSets->pEmptyText, nError);
    }
    void sub_0000000140AC3D60(int& nError);   // 0x0000000140AC3D60
    void sub_0000000140AC3E50(void* pText, int& nError);   // 0x0000000140AC3E50
};
struct Holder : Counts
{
    union { RegexMatcher tObject; };        // 0x10

    __forceinline Holder(const UnicodeString& tText, unsigned int nFlags, int& nError) : tObject(tText, nFlags, nError) {}
    ~Holder();
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void* GetDeleter() override;   // 0x0000000140087430
    void Destroy() override;   // 0x0000000140087420
    void DeleteThis() override;   // 0x0000000140087400
};
__forceinline Shared<RegexMatcher> MakeMatcher(const UnicodeString& tText, unsigned int nFlags, int& nError)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Holder), 16);
    Holder* pHolder = !pMemory ? nullptr : new (pMemory) Holder(tText, nFlags, nError);
    return Shared<RegexMatcher>(&pHolder->tObject, pHolder);
}
extern const char g_00000001417FF5B0[0x24];   // 0x00000001417FF5B0

// What a name has to look like.
struct Rules
{
    void* p00;                              // 0x00
    const char* szLetters;                  // 0x08
    unsigned long long nMinimum;            // 0x10
    unsigned long long nMaximum;            // 0x18
};
// Makes the matcher that checks a name with a number after it.
// 0x0000000141372CD0
Shared<RegexMatcher> sub_0000000141372CD0(const Rules* pRules)
{
    TextStream tText_;
    StringInOutStream& tStream = tText_.tStream;
    const char* szDigits = "\\u0030-\\u0039";
    tStream << "^([" << pRules->szLetters << "][" << szDigits << pRules->szLetters << "]{" << pRules->nMinimum - 1 << "," << pRules->nMaximum - 1 << "})";
    tStream << StringView{ g_00000001417FF5B0, g_00000001417FF5B0[0] ? 0x23ull : 0ull } << "$";
    String tText = tStream.tBuffer.GetText();
    int nError = 0;
    Shared<RegexMatcher> tMatcher = MakeMatcher(sub_0000000140AC1A60(StringPiece(tText)), 0, nError);
    return nError > 0 ? Shared<RegexMatcher>() : tMatcher;
}
