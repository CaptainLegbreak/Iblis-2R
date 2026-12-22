extern "C" unsigned long long strlen(const char* psz);
#pragma intrinsic(strlen)
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

// The six bytes of "Global", without a terminator.
#pragma pack(push, 2)
struct Prefix_140B6D0E0
{
    unsigned int n0;                        // "Glob"
    unsigned short n4;                      // "al"
};
#pragma pack(pop)

// Builds "Global\<path>" into the output buffer; fails with error 0x13 when that would not fit in 255 characters.
// 0x0000000140B6D0E0
int sub_0000000140B6D0E0(char* pOut, void* pUnused, const char* pszPath)
{
    unsigned long long nLength = strlen(pszPath);
    unsigned int nTotal = (unsigned int)nLength + 7;
    Prefix_140B6D0E0 tPrefix = { 0x626F6C47, 0x6C61 };
    if (nTotal > 0xFF)
    {
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Container path '%s' is too long to support.", pszPath);
        return 0x13;
    }
    *(Prefix_140B6D0E0*)pOut = tPrefix;
    pOut[6] = '\\';
    memcpy(pOut + 7, pszPath, (unsigned int)nLength);
    pOut[nTotal] = 0;
    return 0;
}
