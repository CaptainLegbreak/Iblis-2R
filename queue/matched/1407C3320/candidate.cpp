extern "C" unsigned long long strlen(const char* psz);

struct Span_140B1A580
{
    const char* pData;
    unsigned long long nLength;
};

void sub_0000000140BC6CC0(char* pBuffer, int nSize, const void* pArg);   // 0x0000000140BC6CC0
bool sub_0000000140B1A580(Span_140B1A580* pText, int nValue);   // 0x0000000140B1A580

// 0x00000001407C3320
void sub_00000001407C3320(const void* pArg)
{
    char szBuffer[0x30C];
    sub_0000000140BC6CC0(szBuffer, 0x30C, pArg);
    Span_140B1A580 tView;
    tView.pData = szBuffer;
    unsigned long long nLength = szBuffer[0] ? strlen(szBuffer) : 0;
    unsigned int dwFlags = 0x80000000;
    tView.nLength = nLength;
    sub_0000000140B1A580(&tView, dwFlags);
}
