// Turns a float into a string: formats it as %f into a 48-character buffer through the writer, then copies it.
extern void* g_0000000141789030[];   // 0x0000000141789030
struct BufferWriter_140BC1810
{
    void** pVtbl;                                   // 0x00
    char* pBegin;                                   // 0x08
    char* pCursor;                                  // 0x10
    unsigned long long nCapacity;                   // 0x18
};
// A conversion spec: precision -1, type and flags set by the caller.
struct Spec_140BC5040
{
    char unk0x00[0x20];
    long long nPrecision;                           // 0x20
    char cType;                                     // 0x28
    char unk0x29[3];
    int nFlags;                                     // 0x2C
    char unk0x30[4];
    bool b34;                                       // 0x34
};
void sub_0000000140BC2F80(Spec_140BC5040* pSpec, long long nValue, BufferWriter_140BC1810* pWriter);   // 0x0000000140BC2F80
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140BC5540
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[0x10];
    String_140BC5540(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength);
    }
};
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)
inline unsigned long long Length_140BC5540(const char* pText)
{
    return *pText ? strlen(pText) : 0;
}
// The value argument carries a double in its bits.
union Value_140BC5540
{
    double fValue;
    long long nBits;
};

// 0x0000000140BC5540
String_140BC5540 sub_0000000140BC5540(float fValue)
{
    char aBuffer[0x30];
    BufferWriter_140BC1810 tWriter;
    tWriter.pVtbl = g_0000000141789030;
    tWriter.pBegin = aBuffer;
    tWriter.pCursor = aBuffer;
    tWriter.nCapacity = sizeof(aBuffer);
    Spec_140BC5040 tSpec;
    tSpec.nPrecision = -1;
    tSpec.cType = 'f';
    tSpec.nFlags = 10;
    tSpec.b34 = false;
    Value_140BC5540 tValue;
    tValue.fValue = fValue;
    sub_0000000140BC2F80(&tSpec, tValue.nBits, &tWriter);
    if ((unsigned long long)(tWriter.pCursor - tWriter.pBegin) >= tWriter.nCapacity)
        tWriter.pCursor = tWriter.pBegin + tWriter.nCapacity - 1;
    *tWriter.pCursor = 0;
    return String_140BC5540(aBuffer, Length_140BC5540(aBuffer));
}
