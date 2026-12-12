void sub_0000000140BEA420(void* pStream, const char* szFormat, ...); // 0x0000000140BEA420

struct Writer_1407BD220 { void* pStream; bool bWritten; void Write(const char* szText); };

// 0x00000001407BD220
void Writer_1407BD220::Write(const char* szText)
{
    sub_0000000140BEA420(pStream, "%s", szText);
    bWritten = true;
}
