void sub_0000000140BD1DB0(const char** ppText, unsigned long long* pUnused, unsigned int* pChar);   // 0x0000000140BD1DB0
void sub_0000000140BD21F0(char* szPath, unsigned int nLength);   // 0x0000000140BD21F0

// Copies a path character by character, turning '/' into '\\' (each decoded character is written out low byte
// first), and passes the result on.
// 0x0000000140BD2480
void sub_0000000140BD2480(const char* szPath)
{
    char aBuffer[0x400];
    unsigned int nLength = 0;
    char* pOut = aBuffer;
    const char* pText = szPath;
    unsigned int nChar;
    unsigned long long nUnused;
    while (*pText)
    {
        if (nLength < 0x3FC)
        {
            sub_0000000140BD1DB0(&pText, &nUnused, &nChar);
            if (nChar == '/')
                nChar = '\\';
            do
            {
                *pOut = (char)nChar;
                ++nLength;
                ++pOut;
                nChar >>= 8;
            } while (nChar);
        }
    }
    *pOut = 0;
    sub_0000000140BD21F0(aBuffer, nLength);
}
