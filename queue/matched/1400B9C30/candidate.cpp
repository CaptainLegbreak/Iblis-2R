// Copies the name into a bounded local buffer (at most 88 characters) and forwards it with the other arguments.
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

// LTCG inlined the bounded string copy at 0x000000014005C850 here.
inline unsigned long long sub_000000014005C850(char* szDest, const char* szSource, unsigned long long nDestSize)
{
    unsigned long long nLength = strlen(szSource);
    if (nDestSize)
    {
        unsigned long long nCopy = nLength < nDestSize - 1 ? nLength : nDestSize - 1;
        memcpy(szDest, szSource, nCopy);
        szDest[nCopy] = 0;
    }
    return nLength;
}

void sub_00000001400B98A0(const char* szName, void* pContext, float fValue, int nValue);   // 0x00000001400B98A0

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param1_1400B9C30 { void* value; };
// 0x00000001400B9C30
void sub_00000001400B9C30(const char* szName, Param1_1400B9C30 pContext_p, float fValue, int nValue)
{
    void* pContext = pContext_p.value;
    char szBuffer[0x59];
    sub_000000014005C850(szBuffer, szName, sizeof(szBuffer));
    sub_00000001400B98A0(szBuffer, pContext, fValue, nValue);
}
