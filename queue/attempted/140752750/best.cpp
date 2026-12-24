extern "C" unsigned long long strlen(const char* psz);

struct Span_140AA06B0
{
    const char* pData;
    unsigned long long nLength;
};

void sub_0000000140B4C850(char* pBuffer, int nSize, const void* pArg);   // 0x0000000140B4C850
bool sub_0000000140AA06B0(Span_140AA06B0* pText, int nValue);   // 0x0000000140AA06B0

// 0x0000000140752750
void sub_0000000140752750(const void* pArg)
{
    char szBuffer[0x30C];
    sub_0000000140B4C850(szBuffer, 0x30C, pArg);
    Span_140AA06B0 tView;
    tView.pData = szBuffer;
    unsigned long long nLength = szBuffer[0] ? strlen(szBuffer) : 0;
    unsigned int dwFlags = 0x80000000;
    tView.nLength = nLength;
    sub_0000000140AA06B0(&tView, dwFlags);
}
