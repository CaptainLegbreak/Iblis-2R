// Parses a value from text: reads it through a string input stream on the stack, as a bool-like token when the
// text starts with 'b' and as a full value otherwise.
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
struct StreamBase_1412A0280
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
    StreamBase_1412A0280 tBase;     // 0x78
};

struct StreamBase_1412A1710
{
    void* p00;
    void* pBuf;                             // 0x08
    int nState;                             // 0x10
};
struct InStream_1412A1710 : virtual StreamBase_1412A1710
{
    long long nCount;                       // 0x08

    int Peek();   // 0x00000001412A1710
};

int sub_0000000141298690(StringStream_1412A01C0* pStream);   // 0x0000000141298690
// iblis: differs the parsed value is taken as an int here (eax is stored), not as the pointer another caller keeps
struct IStream_1412A1C60;
IStream_1412A1C60& sub_00000001412A1C60(IStream_1412A1C60& tStream, int& nValue);   // 0x00000001412A1C60

// 0x00000001412A0280
void sub_00000001412A0280(const View_140CBA580* pText, int* ppValue)
{
    StringStream_1412A01C0 tStream;
    tStream.pVbTable = g_00000001416D85D0;
    tStream.nCount = 0;
    tStream.tBase.pBuf = &tStream.tWriter;
    tStream.tBase.nState = 0;
    tStream.tBase.pVTable = g_00000001416D9760;
    new (&tStream.tWriter) StringBuffer_140CBA580(*(const View_140CBA580*)pText, 8);

    if (reinterpret_cast<InStream_1412A1710*>(&tStream)->Peek() == 'b')
        *ppValue = sub_0000000141298690(&tStream);
    else
        sub_00000001412A1C60(reinterpret_cast<IStream_1412A1C60&>(tStream), *ppValue);

    sub_00000001402DD0C0(&tStream.tWriter);
    // non-original: the stream's destructor resets its virtual base's vtable; volatile keeps that store, which the
    // compiler would otherwise drop from a plain struct about to go out of scope.
    *(const void* volatile*)((char*)&tStream + tStream.pVbTable[1]) = g_00000001416459C8;
}
