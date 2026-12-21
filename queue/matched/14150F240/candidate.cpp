// Formats a sampling setting as text: its mode name ("SAMPLING", "PARTICIPATION" or empty), ", " and its rate,
// written through a string output stream on the stack, then copies the stream's text out.

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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

struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60
sub_0000000140326C60_Stream* sub_0000000141166420(sub_0000000140326C60_Stream* pThis, float fValue);   // 0x0000000141166420

// The virtual base of the stream: its vtable, the buffer it writes to and its state.
struct StreamBase_14150F240
{
    const void* pVTable;            // 0x00
    Writer1403265B0* pBuf;          // 0x08
    int nState;                     // 0x10
};

// An output stream over a string buffer: the vbtable, the buffer, then the virtual base.
struct StringStream_14150F240
{
    const int* pVbTable;            // 0x00
    Writer1403265B0 tWriter;        // 0x08
    StreamBase_14150F240 tBase;     // 0x70
};

struct Sampling_14150F240
{
    float fRate;                    // 0x00
    int nMode;                      // 0x04
};

// 0x000000014150F240
String_140035890* sub_000000014150F240(String_140035890* pResult, const Sampling_14150F240* pSampling)
{
    StringStream_14150F240 tStream;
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

    String_140035890 tName;
    int nMode = pSampling->nMode;
    if (nMode == 0)
        sub_000000014005CDA0(&tName, "SAMPLING", 8);
    else if (nMode == 1)
        sub_000000014005CDA0(&tName, "PARTICIPATION", 13);
    else
    {
        tName.nSize = 0;
        tName.pData = tName.aBuffer;
        tName.nCapacity = 0x800000000000000F;
        tName.aBuffer[0] = 0;
    }

    sub_0000000140326C60_Stream* pOut = sub_0000000140326C60((sub_0000000140326C60_Stream*)&tStream, tName.pData, tName.nSize);
    pOut = sub_0000000140326C60(pOut, ", ", 2);
    sub_0000000141166420(pOut, pSampling->fRate);

    if (!(tName.nCapacity & 0x8000000000000000))
    {
        char* pData = tName.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }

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
