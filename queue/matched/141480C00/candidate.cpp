// Formats a sampling setting as text: its mode name ("SAMPLING", "PARTICIPATION" or empty), ", " and its rate,
// written through a string output stream on the stack, then copies the stream's text out.

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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

struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770
sub_00000001402DD770_Stream* sub_00000001410E1F70(sub_00000001402DD770_Stream* pThis, float fValue);   // 0x00000001410E1F70

// The virtual base of the stream: its vtable, the buffer it writes to and its state.
struct StreamBase_141480C00
{
    const void* pVTable;            // 0x00
    Writer1402DD0C0* pBuf;          // 0x08
    int nState;                     // 0x10
};

// An output stream over a string buffer: the vbtable, the buffer, then the virtual base.
struct StringStream_141480C00
{
    const int* pVbTable;            // 0x00
    Writer1402DD0C0 tWriter;        // 0x08
    StreamBase_141480C00 tBase;     // 0x70
};

struct Sampling_141480C00
{
    float fRate;                    // 0x00
    int nMode;                      // 0x04
};

// 0x0000000141480C00
String_1400357E0* sub_0000000141480C00(String_1400357E0* pResult, const Sampling_141480C00* pSampling)
{
    StringStream_141480C00 tStream;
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

    String_1400357E0 tName;
    int nMode = pSampling->nMode;
    if (nMode == 0)
        sub_000000014005CDB0(&tName, "SAMPLING", 8);
    else if (nMode == 1)
        sub_000000014005CDB0(&tName, "PARTICIPATION", 13);
    else
    {
        tName.nSize = 0;
        tName.pData = tName.aBuffer;
        tName.nCapacity = 0x800000000000000F;
        tName.aBuffer[0] = 0;
    }

    sub_00000001402DD770_Stream* pOut = sub_00000001402DD770((sub_00000001402DD770_Stream*)&tStream, tName.pData, tName.nSize);
    pOut = sub_00000001402DD770(pOut, ", ", 2);
    sub_00000001410E1F70(pOut, pSampling->fRate);

    if (!(tName.nCapacity & 0x8000000000000000))
    {
        char* pData = tName.pData;
        sub_0000000140B3AC60()->Free(pData);
    }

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
