typedef char* va_list_140279E40;
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

// Logs a formatted message on the Desecrate channel.
// 0x0000000140279E40
void sub_0000000140279E40(void* pUnused, const char* szFormat, ...)
{
    va_list_140279E40 pArgs = reinterpret_cast<char*>(&szFormat) + sizeof(szFormat);
    sub_0000000140B57020("Desecrate", 4, "<>", 0, szFormat, pArgs);
}
