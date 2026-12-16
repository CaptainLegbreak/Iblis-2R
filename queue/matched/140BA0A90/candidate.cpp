extern "C" unsigned long long __cdecl strlen(const char* pString);
struct File_140BA0A90;
char* sub_000000014158112C(char* pBuffer, int nSize, File_140BA0A90* pFile);   // 0x000000014158112C

// Reads the next complete line into the buffer, skipping the pieces of any line too long for it; returns the buffer, or 0 at the end of the file.
// 0x0000000140BA0A90
char* sub_0000000140BA0A90(char* pBuffer, int nSize, File_140BA0A90* pFile)
{
    bool bSkipping = false;
    char* pLine;
    while ((pLine = sub_000000014158112C(pBuffer, nSize, pFile)) != 0)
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
