void sub_0000000140B6F830(void* pStream, const char* szFormat, ...); // 0x0000000140B6F830

struct Writer_14074EEA0 { void* pStream; bool bWritten; void Write(const char* szText); };

// 0x000000014074EEA0
void Writer_14074EEA0::Write(const char* szText)
{
    sub_0000000140B6F830(pStream, "%s", szText);
    bWritten = true;
}
