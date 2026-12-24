extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

// 0x00000001413A7900
bool sub_00000001413A7900(const char* pText, int nLength)
{
    if (nLength < 0)
        nLength = (int)strlen(pText);
    if ((unsigned int)(nLength - 2) > 6)
        return false;
    for (int i = 0; i < nLength; ++i)
    {
        char c = pText[i];
        if ((unsigned char)(c - 'a') > 25 && (unsigned char)(c - 'A') > 25)
            return false;
    }
    return true;
}
