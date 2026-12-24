// Returns data as base64 text: writes it through a string output stream on the stack, then copies the stream's text.
struct Stream_141064240;
void sub_000000014130A900(Stream_141064240* pStream, const unsigned char* pData, unsigned long long nSize);   // 0x000000014130A900

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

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

extern const int g_0000000141645A00[];   // 0x0000000141645A00
extern const char g_0000000141645A68[];   // 0x0000000141645A68
extern const char g_00000001416A5050[];   // 0x00000001416A5050
extern const char g_0000000141645B18[];   // 0x0000000141645B18

// The virtual base of the stream: its vtable, the buffer it writes to and its state.
struct StreamBase_1412EA120
{
    const void* pVTable;            // 0x00
    Writer1402DD0C0* pBuf;          // 0x08
    int nState;                     // 0x10
};

// An output stream over a string buffer: the vbtable, the buffer, then the virtual base.
struct StringStream_1412EA120
{
    const int* pVbTable;            // 0x00
    Writer1402DD0C0 tWriter;        // 0x08
    StreamBase_1412EA120 tBase;     // 0x70
};

struct Bytes_1412EA120
{
    const unsigned char* pData;     // 0x00
    unsigned long long nSize;       // 0x08
};

// 0x00000001412EA120
String_1400357E0* sub_00000001412EA120(String_1400357E0* pResult, const Bytes_1412EA120* pBytes)
{
    StringStream_1412EA120 tStream;
    tStream.pVbTable = g_0000000141645A00;
    tStream.tBase.pBuf = &tStream.tWriter;
    tStream.tBase.pVTable = g_00000001416A5050;
    tStream.tBase.nState = 0;
    Writer1402DD0C0* pWriter = &tStream.tWriter;
    pWriter->pVTable = g_0000000141645A68;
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

    sub_000000014130A900((Stream_141064240*)&tStream, pBytes->pData, pBytes->nSize);

    unsigned long long nLength = pWriter->pCursor - pWriter->pStart;
    if (nLength > pWriter->nLength)
    {
        pWriter->pBuffer[nLength] = 0;
        pWriter->nLength = nLength;
    }
    sub_000000014005CDB0(pResult, pWriter->pBuffer, pWriter->nLength);

    sub_00000001402DD0C0(pWriter);
    // non-original: the stream's destructor resets its virtual base's vtable; volatile keeps that store, which the
    // compiler would otherwise drop from a plain struct about to go out of scope.
    *(const void* volatile*)((char*)&tStream + tStream.pVbTable[1]) = g_0000000141645B18;
    return pResult;
}
