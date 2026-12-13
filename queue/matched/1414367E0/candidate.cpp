extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
// 0x00000001414367E0
bool sub_00000001414367E0(const char* szCode, int nLength)
{
    if (nLength < 0)
        nLength = (int)strlen(szCode);
    if (nLength != 4)
        return false;
    for (long long i = 0; i < 4; ++i)
    {
        char c = szCode[i];
        if (!((unsigned char)(c - 'a') <= 25 || (unsigned char)(c - 'A') <= 25))
            return false;
    }
    return true;
}
