// Parses a value from text through a string input stream on the stack (read by 0x1412A17B0).
#include <new>

struct Writer1402DD0C0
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
void sub_00000001402DD0C0(Writer1402DD0C0* pWriter);   // 0x00000001402DD0C0

struct View_140CBA580;
struct StringBuffer_140CBA580
{
    StringBuffer_140CBA580(const View_140CBA580& tView, unsigned nNewMode);   // 0x0000000140CBA580
};

extern const int g_00000001416D85D0[];   // 0x00000001416D85D0
extern const char g_00000001416D9760[];   // 0x00000001416D9760
extern const char g_00000001416459C8[];   // 0x00000001416459C8

// The virtual base of the stream: its vtable, the buffer it reads from and its state.
struct StreamBase_1412A01C0
{
    const void* pVTable;            // 0x00
    Writer1402DD0C0* pBuf;          // 0x08
    int nState;                     // 0x10
};

// An input stream over a string buffer: the vbtable, the count of the last read, the buffer, then the
// virtual base.
struct StringStream_1412A01C0
{
    const int* pVbTable;            // 0x00
    long long nCount;               // 0x08
    Writer1402DD0C0 tWriter;        // 0x10
    StreamBase_1412A01C0 tBase;     // 0x78
};

struct Value_1412A0400;
void sub_00000001412A17B0(StringStream_1412A01C0* pStream, Value_1412A0400* pValue);   // 0x00000001412A17B0

// 0x00000001412A0400
void sub_00000001412A0400(const View_140CBA580* pText, Value_1412A0400* pValue)
{
    StringStream_1412A01C0 tStream;
    tStream.pVbTable = g_00000001416D85D0;
    tStream.nCount = 0;
    tStream.tBase.pBuf = &tStream.tWriter;
    tStream.tBase.nState = 0;
    tStream.tBase.pVTable = g_00000001416D9760;
    new (&tStream.tWriter) StringBuffer_140CBA580(*(const View_140CBA580*)pText, 8);
    sub_00000001412A17B0(&tStream, pValue);
    sub_00000001402DD0C0(&tStream.tWriter);
    // non-original: the stream's destructor resets its virtual base's vtable; volatile keeps that store, which the
    // compiler would otherwise drop from a plain struct about to go out of scope.
    *(const void* volatile*)((char*)&tStream + tStream.pVbTable[1]) = g_00000001416459C8;
}
