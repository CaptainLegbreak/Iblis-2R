extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
        // non-original: one more use of the parameter, no code, which settles the order the registers are given out in
        if (szPath) { _ReadWriteBarrier(); }
        if (nLength >= 0x3FC)
            break;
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
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
        }
    }
    *pOut = 0;
    sub_0000000140BD21F0(aBuffer, nLength);
}
