// iblis: differs it returns the stream, which the others do not use
#include <chrono>
#include <atomic>
// 0x1402DD7E0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_1402DD7E0 {
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)

struct sub_00000001402DD770_Buffer
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Unk20() = 0;
    virtual void Unk28() = 0;
    virtual void Unk30() = 0;
    virtual void Unk38() = 0;
    virtual void Unk40() = 0;
    virtual void Unk48() = 0;
    virtual long long Write(const char* pData, long long nCount) = 0;   // 0x50
};

struct sub_00000001402DD770_Base
{
    void* pVtable;                              // 0x00
    sub_00000001402DD770_Buffer* pBuffer;       // 0x08
    int nState;                                 // 0x10
};

struct sub_00000001402DD770_Stream
{
    int* pVbTable;                              // 0x00

    sub_00000001402DD770_Base* Base()
    {
        return reinterpret_cast<sub_00000001402DD770_Base*>(reinterpret_cast<char*>(this) + pVbTable[1]);
    }
};

sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

// The body of 0x1402DD770, which link-time code generation inlined for the constant "(null)" write.
inline sub_00000001402DD770_Stream* WriteInline(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount)
{
    if (nCount > 0)
    {
        int nState = pThis->Base()->nState;
        if (!nState)
        {
            if (pThis->Base()->pBuffer->Write(pData, nCount) != nCount)
                pThis->Base()->nState |= 1;
        }
        else
        {
            pThis->Base()->nState = nState | 1;
        }
    }
    return pThis;
}

inline long long StringLength(const char* pString)
{
    if (*pString)
        return strlen(pString);
    return 0;
}

// 0x00000001402DD7E0
static __declspec(noinline) sub_00000001402DD770_Stream* sub_00000001402DD7E0(sub_00000001402DD770_Stream* pThis, const char* pString)
{
    if (pString)
        return sub_00000001402DD770(pThis, pString, StringLength(pString));
    return WriteInline(pThis, "(null)", 6);
}
}
#include <chrono>
#include <atomic>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" unsigned long long strlen(const char*);
#pragma intrinsic(strlen)

// A string with its own storage.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// The state behind a setting that holds one byte, here the least level that is logged: its flags at 0xA8 and the value at
// 0x179. It is the type that 0x1412A2C50 changes (it reads the new value from text and writes it with a locked exchange,
// 0x1412A2C65): 0x1412A0A60, which writes such a setting out, reads the same flags and byte from one object (0x1412A0AE9, 0x1412A0AFC).
struct Sink_141286450
{
    char pad000[0xA8];
    unsigned int nFlags;                    // 0xA8
    char pad0AC[0x179 - 0xAC];
    std::atomic<unsigned char> nMinLevel;       // 0x179  atomic: written by the locked xchg at 0x1412A2C65

    bool IsOverride() const { return (nFlags >> 4) & 1; }
};
// A category's name.
struct Name_141286450
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08

    const char* data() const { return pText; }
    unsigned long long size() const { return nLength; }
};
struct Category_141286450
{
    Name_141286450 tName;                   // 0x00
    char pad10[0x18];
    Sink_141286450* pSink;                 // 0x28
};
extern char g_0000000141DCE1A0[];   // 0x0000000141DCE1A0
extern std::atomic<long long> g_0000000141DCE268;   // 0x0000000141DCE268
// iblis: differs an atomic: 0x141287C97 writes it with a locked xchg; other units read it as a plain number
bool sub_00000001412A3530();   // 0x00000001412A3530
bool sub_00000001412A3480(int nLevel);   // 0x00000001412A3480

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct Writer_141286450
{
    void* aData[0x11];

    Writer_141286450();   // 0x0000000140C04AF0
};
// One log message; it goes out when the object is destroyed.
struct LogMessage_141286450
{
    Category_141286450** ppCategory;       // 0x00
    int nLevel;                             // 0x08
    String_1400357E0 tCategory;             // 0x10
    String_1400357E0 tFile;                 // 0x38
    int nLine;                              // 0x60
    Writer_141286450 tWriter;              // 0x68
    bool bRegistered;                       // 0xF0

    __forceinline LogMessage_141286450(Category_141286450*& pCategory, int nTheLevel, const char* szFile, int nTheLine)
        : ppCategory(&pCategory), nLevel(nTheLevel), tCategory(pCategory->tName.data(), pCategory->tName.size()), tFile(szFile, strlen(szFile)), nLine(nTheLine), bRegistered(true) {}
    ~LogMessage_141286450();   // 0x00000001412A4F20
    __forceinline sub_00000001402DD770_Stream* Stream() { return (sub_00000001402DD770_Stream*)&tWriter; }
};
inline int MinLevel_141286450()
{
    Category_141286450* pCategory = (*(Category_141286450**)g_0000000141DCE1A0);
    if (pCategory->pSink && pCategory->pSink->IsOverride() && g_0000000141DCE268)
        GetCurrentThreadId();
    return pCategory->pSink->nMinLevel.load();
}
inline bool IsLogged_141286450(int nLevel)
{
    return sub_00000001412A3530() && MinLevel_141286450() <= nLevel && sub_00000001412A3480(nLevel);
}

inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const StringView& tText)
{
    return *sub_00000001402DD770(&tStream, tText.pData, tText.nSize);
}
template <int N> inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const char (&szText)[N])
{
    return *sub_00000001402DD770(&tStream, szText, N - 1);
}
#define LOG_ERROR_141286450 if (IsLogged_141286450(4)) *LogMessage_141286450((*(Category_141286450**)g_0000000141DCE1A0), 4, "", 0).Stream()

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868

// The time since 1970.
inline std::chrono::nanoseconds Now_141286450()
{
    D2FileTimeStrc tFile;
    g_0000000141C2D868(&tFile);
    union { D2FileTimeStrc t; long long n; } tValue;
    tValue.t.dwHighDateTime = tFile.dwHighDateTime;
    tValue.t.dwLowDateTime = tFile.dwLowDateTime;
    typedef std::chrono::duration<long long, std::ratio<1, 10000000>> Ticks;
    std::chrono::nanoseconds t = Ticks(tValue.n);
    t -= Ticks(116444736000000000ll);
    return t;
}
inline unsigned int NowMilliseconds_141286450() { return (unsigned int)std::chrono::duration_cast<std::chrono::milliseconds>(Now_141286450()).count(); }
sub_00000001402DD770_Stream* sub_00000001410A4810(sub_00000001402DD770_Stream* pStream, int nValue);   // 0x00000001410A4810
// iblis: differs returns the stream it was given, which the loggers go on with
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, unsigned int nValue)
{
    return *sub_00000001410A4810(&tStream, (int)nValue);
}
__forceinline sub_00000001402DD770_Stream* call_1402DD7E0(sub_00000001402DD770_Stream* a0, const char* a1) { return (sub_00000001402DD770_Stream*)callee_1402DD7E0::sub_00000001402DD7E0((callee_1402DD7E0::sub_00000001402DD770_Stream*)a0, a1); }
// Text that ends at its zero.
struct Text_141286450
{
    const char* const& sz;
};
inline sub_00000001402DD770_Stream& operator<<(sub_00000001402DD770_Stream& tStream, const Text_141286450& tText)
{
    return *call_1402DD7E0(&tStream, tText.sz);
}

// Measures how long an event's handlers take.
struct Timer_141286450
{
    const char* szEvent;                    // 0x00
    unsigned int nStart;                    // 0x08: in milliseconds

    ~Timer_141286450();
};

// Logs an event whose handlers took more than a tenth of a second.
// 0x0000000141286450
Timer_141286450::~Timer_141286450()
{
    const unsigned int nElapsed = NowMilliseconds_141286450() - nStart;
    if (nElapsed > 100)
        LOG_ERROR_141286450 << "Event: " << Text_141286450{ szEvent } << " executed for " << nElapsed << " ms which results in laggy UI";
}
