// Parses a value from text: reads it through a string input stream on the stack, as a bool-like token when the
// text starts with 'b' and as a full value otherwise.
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

// The virtual base of the stream: its vtable, the buffer it reads from and its state.
struct StreamBase_141326830
{
    const void* pVTable;            // 0x00
    Writer1403265B0* pBuf;          // 0x08
    int nState;                     // 0x10
};

// An input stream over a string buffer: the vbtable, the count of the last read, the buffer, then the
// virtual base.
struct StringStream_141326770
{
    const int* pVbTable;            // 0x00
    long long nCount;               // 0x08
    Writer1403265B0 tWriter;        // 0x10
    StreamBase_141326830 tBase;     // 0x78
};

struct StreamBase_141327CC0
{
    void* p00;
    void* pBuf;                             // 0x08
    int nState;                             // 0x10
};
struct InStream_141327CC0 : virtual StreamBase_141327CC0
{
    long long nCount;                       // 0x08

    int Peek();   // 0x0000000141327CC0
};

int sub_000000014131EC40(StringStream_141326770* pStream);   // 0x000000014131EC40
// iblis: differs the parsed value is taken as an int here (eax is stored), not as the pointer another caller keeps
struct IStream_141328210;
IStream_141328210& sub_0000000141328210(IStream_141328210& tStream, int& nValue);   // 0x0000000141328210

// 0x0000000141326830
void sub_0000000141326830(const View_140D3D990* pText, int* ppValue)
{
    StringStream_141326770 tStream;
    tStream.pVbTable = g_00000001417C5BD8;
    tStream.nCount = 0;
    tStream.tBase.pBuf = &tStream.tWriter;
    tStream.tBase.nState = 0;
    tStream.tBase.pVTable = g_00000001417C6D48;
    new (&tStream.tWriter) StringBuffer_140D3D990(*(const View_140D3D990*)pText, 8);

    if (reinterpret_cast<InStream_141327CC0*>(&tStream)->Peek() == 'b')
        *ppValue = sub_000000014131EC40(&tStream);
    else
        sub_0000000141328210(reinterpret_cast<IStream_141328210&>(tStream), *ppValue);

    sub_00000001403265B0(&tStream.tWriter);
    // non-original: the stream's destructor resets its virtual base's vtable; volatile keeps that store, which the
    // compiler would otherwise drop from a plain struct about to go out of scope.
    *(const void* volatile*)((char*)&tStream + tStream.pVbTable[1]) = g_0000000141732030;
}
