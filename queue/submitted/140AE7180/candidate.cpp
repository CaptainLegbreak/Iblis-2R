extern "C" unsigned long long __cdecl strlen(const char* pString);
#pragma intrinsic(strlen)

// Shortest run of characters between '_' or '-' separators (the last run is not counted); the whole length when
// there is no separator.
// 0x0000000140AE7180
int sub_0000000140AE7180(const char* pName)
{
    int nLength = (int)strlen(pName);
    int nShortest = nLength;
    int nRun = 0;
    bool bNewRun = true;
    for (int i = 0; i < nLength; i++)
    {
        char c = pName[i];
        if (c == '_' || c == '-')
        {
            if (nRun && nRun < nShortest)
                nShortest = nRun;
            bNewRun = true;
        }
        else
        {
            if (bNewRun)
                nRun = 0;
            nRun++;
            bNewRun = false;
        }
    }
    return nShortest;
}
