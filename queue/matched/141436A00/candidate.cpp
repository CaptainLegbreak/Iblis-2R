// True when the code is 2 to 8 characters long and every character is a letter or a digit.
// A negative length means a NUL-terminated string.
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

// 0x0000000141436A00
bool sub_0000000141436A00(const char* pCode, int nLength)
{
    if (nLength < 0)
        nLength = (int)strlen(pCode);
    if ((unsigned int)(nLength - 2) > 6)
        return false;
    for (int i = 0; i < nLength; i++)
    {
        unsigned char c = pCode[i];
        if ((unsigned char)(c - 'a') > 25 && (unsigned char)(c - 'A') > 25 && (unsigned char)(c - '0') > 9)
            return false;
    }
    return true;
}
