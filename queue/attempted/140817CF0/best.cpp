extern "C" char* __cdecl strncpy(char* szDest, const char* szSource, unsigned long long nCount);
void sub_0000000140806260(unsigned int* pFlags, void* p2, ...);   // 0x0000000140806260

// Reports a pair-of-integers syntax error for the setting, quoting up to 64 characters of the offending text; always
// returns 0.
// 0x0000000140817CF0
int sub_0000000140817CF0(const char* szText, unsigned int nLength, const char* szName, unsigned int* pFlags)
{
    char szBuffer[0x41] = {};
    if (nLength >= 0x40)
        nLength = 0x40;
    strncpy(szBuffer, szText, nLength);
    sub_0000000140806260(pFlags, (void*)"syntax error in [%s]: \"%s\", expecting \"%s(i0,i1)\", with 'i0' and 'i1' two 32-bits integers",
                         szName, szBuffer, szName);
    return 0;
}
