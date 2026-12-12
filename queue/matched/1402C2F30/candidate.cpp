typedef char* va_list_1402C2F30;
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

// Logs a formatted message on the Desecrate channel.
// 0x00000001402C2F30
void sub_00000001402C2F30(void* pUnused, const char* szFormat, ...)
{
    va_list_1402C2F30 pArgs = reinterpret_cast<char*>(&szFormat) + sizeof(szFormat);
    sub_0000000140BD1C10("Desecrate", 4, "<>", 0, szFormat, pArgs);
}
