// Turns an unsigned integer into a wide string: formats it as %u into a 32-character buffer through the writer, then copies it.
extern void* g_0000000141789000[];   // 0x0000000141789000
struct WideWriter_140BC5A90
{
    void** pVtbl;                                   // 0x00
    wchar_t* pBegin;                                   // 0x08
    wchar_t* pCursor;                                  // 0x10
    unsigned long long nCapacity;                   // 0x18
};
// A conversion spec: precision -1, type and flags set by the caller.
struct WideSpec_140BC5A90
{
    char unk0x00[0x20];
    long long nPrecision;                           // 0x20
    wchar_t cType;                                  // 0x28
    char unk0x2A[2];
    int nFlags;                                     // 0x2C
    char unk0x30[4];
    bool b34;                                       // 0x34
};
void sub_0000000140BC3D10(WideSpec_140BC5A90* pSpec, unsigned long long nValue, WideWriter_140BC5A90* pWriter);   // 0x0000000140BC3D10
struct WideString_140A2CEF0;
void sub_0000000140A2CBF0(WideString_140A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x0000000140A2CBF0
struct String_140BC5980
{
    wchar_t* pData;
    unsigned long long nSize;
    long long nCapacity;
    wchar_t aBuffer[0x8];
    String_140BC5980(const wchar_t* pText, unsigned long long nLength)
    {
        sub_0000000140A2CBF0(reinterpret_cast<WideString_140A2CEF0*>(this), pText, nLength);
    }
};
extern "C" unsigned long long __cdecl wcslen(const wchar_t* pText);
#pragma intrinsic(wcslen)
inline unsigned long long Length_140BC5980(const wchar_t* pText)
{
    return *pText ? wcslen(pText) : 0;
}
// 0x0000000140BC5980
String_140BC5980 sub_0000000140BC5980(unsigned int nValue)
{
    wchar_t aBuffer[0x20];
    WideWriter_140BC5A90 tWriter;
    tWriter.pVtbl = g_0000000141789000;
    tWriter.pBegin = aBuffer;
    tWriter.pCursor = aBuffer;
    tWriter.nCapacity = sizeof(aBuffer) / sizeof(aBuffer[0]);
    WideSpec_140BC5A90 tSpec;
    tSpec.nPrecision = -1;
    tSpec.cType = L'u';
    tSpec.nFlags = 5;
    tSpec.b34 = false;
    sub_0000000140BC3D10(&tSpec, nValue, &tWriter);
    if ((unsigned long long)(tWriter.pCursor - tWriter.pBegin) >= tWriter.nCapacity)
        tWriter.pCursor = tWriter.pBegin + tWriter.nCapacity - 1;
    *tWriter.pCursor = 0;
    return String_140BC5980(aBuffer, Length_140BC5980(aBuffer));
}
