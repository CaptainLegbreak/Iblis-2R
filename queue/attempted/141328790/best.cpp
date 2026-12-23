#include <new>

struct Writer1403265B0
{
    const void* pVTable;            // 0x00
    char* _unk0x08;                 // 0x08
    char* _unk0x10;                 // 0x10
    char* _unk0x18;                 // 0x18
    char* pStart;                   // 0x20
    char* pCursor;                  // 0x28
    char* _unk0x30;                 // 0x30
    char* pBuffer;                  // 0x38
    unsigned long long nLength;     // 0x40
    long long nCapacity;            // 0x48
    char aInline[16];               // 0x50
    int nMode;                      // 0x60
};
void sub_00000001403265B0(Writer1403265B0* pWriter);   // 0x00000001403265B0

struct View_140D3D990;
struct StringBuffer_140D3D990
{
    StringBuffer_140D3D990(const View_140D3D990& tView, unsigned nNewMode);   // 0x0000000140D3D990
};

extern const int g_00000001417C5BD8[];   // 0x00000001417C5BD8
extern const char g_00000001417C6D48[];   // 0x00000001417C6D48
extern const char g_0000000141732030[];   // 0x0000000141732030
extern const char g_00000001417320E0[];   // 0x00000001417320E0

// The virtual base of the stream: its vtable, the buffer it reads from and its state.
struct StreamBase_141326770
{
    const void* pVTable;            // 0x00
    Writer1403265B0* pBuf;          // 0x08
    int nState;                     // 0x10
};

// An input stream over a string buffer: the vbtable, the count of the last read, the buffer, then the
// virtual base.
struct IStream_141328210
{
    const int* pVbTable;            // 0x00
    long long nCount;               // 0x08
    Writer1403265B0 tWriter;        // 0x10
    StreamBase_141326770 tBase;     // 0x78
};
struct Clock_14132F630;
Clock_14132F630* sub_000000014132F630(Clock_14132F630* pStream, unsigned long long* pTime);   // 0x000000014132F630

struct FileTime
{
    unsigned int dwLow;
    unsigned int dwHigh;
};
typedef void (*GetSystemTimeFn_141328790)(FileTime* pTime);
extern GetSystemTimeFn_141328790 g_0000000141D1CA40;   // 0x0000000141D1CA40

struct Session_141328790
{
    char unk0x00[0xAC];
    int nSeconds;                           // 0xAC
    int nB0;                                // 0xB0
    char unk0xB4[0x180 - 0xB4];
    unsigned long long nTime;               // 0x180
};
struct Setter_141328790
{
    void* p00;                              // 0x00
    Session_141328790* pSession;           // 0x08
};
inline unsigned long long Parse_141328790(const View_140D3D990* pText)
{
    unsigned long long nTime = 0;
    IStream_141328210 tStream;
    tStream.pVbTable = g_00000001417C5BD8;
    tStream.nCount = 0;
    tStream.tBase.pBuf = &tStream.tWriter;
    tStream.tBase.nState = 0;
    tStream.tBase.pVTable = g_00000001417C6D48;
    new (&tStream.tWriter) StringBuffer_140D3D990(*pText, 8);
    sub_000000014132F630(reinterpret_cast<Clock_14132F630*>(&tStream), &nTime);
    sub_00000001403265B0(&tStream.tWriter);
    // non-original: the stream's destructor resets its virtual base's vtable; volatile keeps that store, which the
    // compiler would otherwise drop from a plain struct about to go out of scope.
    *(const void* volatile*)((char*)&tStream + tStream.pVbTable[1]) = g_0000000141732030;
    *(const void* volatile*)&tStream.tBase.pVTable = g_00000001417320E0;
    return nTime;
}
inline long long Now_141328790()
{
    FileTime tFile;
    g_0000000141D1CA40(&tFile);
    union { FileTime t; long long n; } tValue;
    tValue.t.dwHigh = tFile.dwHigh;
    tValue.t.dwLow = tFile.dwLow;
    return (tValue.n - 116444736000000000ll) * 100;
}

// Sets a session's server time from its text, and when that was.
// 0x0000000141328790
void sub_0000000141328790(Setter_141328790* pSetter, const View_140D3D990* pText)
{
    pSetter->pSession->nTime = Parse_141328790(pText);
    pSetter->pSession->nB0 = -1;
    pSetter->pSession->nSeconds = (int)(Now_141328790() / 1000000000);
}
