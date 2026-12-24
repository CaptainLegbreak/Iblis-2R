// Turns an unsigned 32-bit integer into a string: formats it as %u into a 32-character buffer through the writer, then copies it.
extern void* g_000000014169BD98[];   // 0x000000014169BD98
struct BufferWriter_140B474D0
{
    void** pVtbl;                                   // 0x00
    char* pBegin;                                   // 0x08
    char* pCursor;                                  // 0x10
    unsigned long long nCapacity;                   // 0x18
};
// A conversion spec: precision -1, type and flags set by the caller (named after its first verified user).
struct Spec_140B4AD00
{
    char unk0x00[0x20];
    long long nPrecision;                           // 0x20
    char cType;                                     // 0x28
    char unk0x29[3];
    int nFlags;                                     // 0x2C
    char unk0x30[4];
    bool b34;                                       // 0x34
};
void sub_0000000140B48C40(Spec_140B4AD00* pSpec, long long nValue, BufferWriter_140B474D0* pWriter);   // 0x0000000140B48C40
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_140B4AF00
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[0x10];
    String_140B4AF00(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength);
    }
};
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)
inline unsigned long long Length_140B4AF00(const char* pText)
{
    return *pText ? strlen(pText) : 0;
}
// 0x0000000140B4AF00
String_140B4AF00 sub_0000000140B4AF00(unsigned int nValue)
{
    char aBuffer[0x20];
    BufferWriter_140B474D0 tWriter;
    tWriter.pVtbl = g_000000014169BD98;
    tWriter.pBegin = aBuffer;
    tWriter.pCursor = aBuffer;
    tWriter.nCapacity = sizeof(aBuffer);
    Spec_140B4AD00 tSpec;
    tSpec.nPrecision = -1;
    tSpec.cType = 'u';
    tSpec.nFlags = 4;
    tSpec.b34 = false;
    sub_0000000140B48C40(&tSpec, nValue, &tWriter);
    if ((unsigned long long)(tWriter.pCursor - tWriter.pBegin) >= tWriter.nCapacity)
        tWriter.pCursor = tWriter.pBegin + tWriter.nCapacity - 1;
    *tWriter.pCursor = 0;
    return String_140B4AF00(aBuffer, Length_140B4AF00(aBuffer));
}
