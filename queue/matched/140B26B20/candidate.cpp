extern "C" unsigned long long __cdecl strlen(const char* pString);
struct File_140B26B20;
char* sub_00000001414F2A0C(char* pBuffer, int nSize, File_140B26B20* pFile);   // 0x00000001414F2A0C

// Reads the next complete line into the buffer, skipping the pieces of any line too long for it; returns the buffer, or 0 at the end of the file.
// 0x0000000140B26B20
char* sub_0000000140B26B20(char* pBuffer, int nSize, File_140B26B20* pFile)
{
    bool bSkipping = false;
    char* pLine;
    while ((pLine = sub_00000001414F2A0C(pBuffer, nSize, pFile)) != 0)
    {
        unsigned long long nLength = strlen(pLine);
        if (nLength && pLine[nLength - 1] == '\n')
        {
            if (!bSkipping)
                return pLine;
            bSkipping = false;
        }
        else
        {
            bSkipping = true;
        }
    }
    return 0;
}
