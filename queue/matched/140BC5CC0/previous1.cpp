// 0x0000000140BC5CC0  turns a double into a wide string: formats it as %f through the writer, then copies it.
extern void* g_0000000141789000[];   // 0x0000000141789000
struct WideWriter_140BC5A90
{
    void** pVtbl;                                   // 0x00
    wchar_t* pBegin;                                // 0x08
    wchar_t* pCursor;                               // 0x10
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
struct WideString_140BC5A90
{
    wchar_t* pData;
    unsigned long long nSize;
    long long nCapacity;
    wchar_t aBuffer[0x10];
    WideString_140BC5A90(const wchar_t* pText, unsigned long long nLength)
    {
        sub_0000000140A2CBF0(reinterpret_cast<WideString_140A2CEF0*>(this), pText, nLength);
    }
};
extern "C" unsigned long long __cdecl wcslen(const wchar_t* pText);
#pragma intrinsic(wcslen)
inline unsigned long long Length_140BC5A90(const wchar_t* pText)
{
    return *pText ? wcslen(pText) : 0;
}
// 0x0000000140BC5CC0
WideString_140BC5A90 sub_0000000140BC5CC0(double fValue)
{
    wchar_t aBuffer[0x13e];
    WideWriter_140BC5A90 tWriter;
    tWriter.pVtbl = g_0000000141789000;
    tWriter.pBegin = aBuffer;
    tWriter.pCursor = aBuffer;
    tWriter.nCapacity = 0x13e;
    WideSpec_140BC5A90 tSpec;
    tSpec.nPrecision = -1;
    tSpec.cType = L'f';
    tSpec.nFlags = 10;
    tSpec.b34 = false;
    union
    {
        double d;
        unsigned long long u;
    } tValue;
    tValue.d = fValue;
    sub_0000000140BC3D10(&tSpec, tValue.u, &tWriter);
    if ((unsigned long long)(tWriter.pCursor - tWriter.pBegin) >= tWriter.nCapacity)
        tWriter.pCursor = tWriter.pBegin + tWriter.nCapacity - 1;
    *tWriter.pCursor = 0;
    return WideString_140BC5A90(aBuffer, Length_140BC5A90(aBuffer));
}
