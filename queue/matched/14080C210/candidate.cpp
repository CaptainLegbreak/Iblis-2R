extern "C" char* __cdecl strncpy(char* szDest, const char* szSource, unsigned long long nCount);

void sub_0000000140806280(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806280

// 0x000000014080C210
void sub_000000014080C210(unsigned int* pFlags, const char* szText)
{
    char szBuffer[256];
    strncpy(szBuffer, szText, sizeof(szBuffer) - 1);
    szBuffer[sizeof(szBuffer) - 1] = '\0';
    sub_0000000140806280(pFlags, (void*)"Text loader: Syntax error in [float]: \"%s\", expecting \"f0\", with 'f0' a floating-point number", szBuffer);
}
