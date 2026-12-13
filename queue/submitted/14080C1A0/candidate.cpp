extern "C" char* __cdecl strncpy(char* szDest, const char* szSource, unsigned long long nCount);

void sub_0000000140806280(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806280

// 0x000000014080C1A0
void sub_000000014080C1A0(unsigned int* pFlags, const char* szText)
{
    char szBuffer[256];
    strncpy(szBuffer, szText, sizeof(szBuffer) - 1);
    szBuffer[sizeof(szBuffer) - 1] = '\0';
    sub_0000000140806280(pFlags, (void*)"Text loader: Syntax error in [unsigned int]: \"%s\", expecting \"u0\", with 'u0' a 32-bits unsigned integer", szBuffer);
}
