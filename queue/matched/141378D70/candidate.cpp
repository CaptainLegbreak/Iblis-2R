// Returns data as base64 text: writes it through a string output stream on the stack, then copies the stream's text.
struct Stream_1410E8510;
void sub_0000000141399760(Stream_1410E8510* pStream, const unsigned char* pData, unsigned long long nSize);   // 0x0000000141399760

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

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

extern const int g_0000000141732028[];   // 0x0000000141732028
extern const char g_0000000141732118[];   // 0x0000000141732118
extern const char g_0000000141792910[];   // 0x0000000141792910
extern const char g_0000000141732110[];   // 0x0000000141732110

// The virtual base of the stream: its vtable, the buffer it writes to and its state.
struct StreamBase_141378D70
{
    const void* pVTable;            // 0x00
    Writer1403265B0* pBuf;          // 0x08
    int nState;                     // 0x10
};

// An output stream over a string buffer: the vbtable, the buffer, then the virtual base.
struct StringStream_141378D70
{
    const int* pVbTable;            // 0x00
    Writer1403265B0 tWriter;        // 0x08
    StreamBase_141378D70 tBase;     // 0x70
};

struct Bytes_141378D70
{
    const unsigned char* pData;     // 0x00
    unsigned long long nSize;       // 0x08
};

// 0x0000000141378D70
String_140035890* sub_0000000141378D70(String_140035890* pResult, const Bytes_141378D70* pBytes)
{
    StringStream_141378D70 tStream;
    tStream.pVbTable = g_0000000141732028;
    tStream.tBase.pBuf = &tStream.tWriter;
    tStream.tBase.pVTable = g_0000000141792910;
    tStream.tBase.nState = 0;
    Writer1403265B0* pWriter = &tStream.tWriter;
    pWriter->pVTable = g_0000000141732118;
    pWriter->_unk0x08 = nullptr;
    pWriter->_unk0x10 = nullptr;
    pWriter->_unk0x18 = nullptr;
    pWriter->pStart = nullptr;
    pWriter->pCursor = nullptr;
    pWriter->_unk0x30 = nullptr;
    pWriter->nLength = 0;
    pWriter->pBuffer = pWriter->aInline;
    pWriter->nCapacity = 0x800000000000000F;
    pWriter->pBuffer[0] = 0;
    pWriter->nMode = 0x10;

    sub_0000000141399760((Stream_1410E8510*)&tStream, pBytes->pData, pBytes->nSize);

    unsigned long long nLength = pWriter->pCursor - pWriter->pStart;
    if (nLength > pWriter->nLength)
    {
        pWriter->pBuffer[nLength] = 0;
        pWriter->nLength = nLength;
    }
    sub_000000014005CDA0(pResult, pWriter->pBuffer, pWriter->nLength);

    sub_00000001403265B0(pWriter);
    // non-original: the stream's destructor resets its virtual base's vtable; volatile keeps that store, which the
    // compiler would otherwise drop from a plain struct about to go out of scope.
    *(const void* volatile*)((char*)&tStream + tStream.pVbTable[1]) = g_0000000141732110;
    return pResult;
}
