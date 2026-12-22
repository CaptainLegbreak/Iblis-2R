extern "C" char* __cdecl strncpy(char* szDest, const char* szSource, unsigned long long nCount);
// The verified body of 0x0000000140806260, here because the caller was compiled knowing it (LTCG).
// 0x0000000140806260
static __declspec(noinline) void sub_0000000140806260(unsigned int* pFlags, void* p2, ...)
{
    *pFlags |= 0x20003;
}

// Reports a pair-of-integers syntax error for the setting, quoting up to 64 characters of the offending text; always
// returns 0.
// 0x0000000140817CF0
int sub_0000000140817CF0(const char* szText, unsigned int nLength, const char* szName, unsigned int* pFlags)
{
    char szBuffer[0x40] = {};
    nLength = nLength < sizeof(szBuffer) ? nLength : sizeof(szBuffer);
    strncpy(szBuffer, szText, nLength);
    sub_0000000140806260(pFlags, (void*)"syntax error in [%s]: \"%s\", expecting \"%s(i0,i1)\", with 'i0' and 'i1' two 32-bits integers",
                         szName, szBuffer, szName);
    return 0;
}
