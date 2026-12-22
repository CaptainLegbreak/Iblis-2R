// Reverses each run of 16-bit characters in place; a doubled pair of doubled characters (s[i] == s[i+1] and
// s[i+2] == s[i+3]) ends a run, and the character before each finished run (after the first) takes the run's new
// first character.
inline void Reverse_1410CF770(unsigned short* pText, unsigned int nFirst, unsigned int nLast)
{
    for (unsigned int j = nFirst; j <= (nFirst + nLast) >> 1; ++j)
    {
        unsigned short* pFar = &pText[nFirst - j + nLast];
        unsigned short* pNear = &pText[j];
        unsigned short c = *pNear;
        *pNear = *pFar;
        *pFar = c;
    }
}

// 0x00000001410CF770
void sub_00000001410CF770(unsigned short* pText, unsigned int nCount)
{
    unsigned int i = 0;
    unsigned int nStart = 0;
    for (; i < nCount; )
    {
        if (i == nCount - 1)
        {
            Reverse_1410CF770(pText, nStart, i);
            if (nStart)
                pText[nStart - 1] = pText[nStart];
            ++i;
        }
        else if (pText[i] == pText[i + 1] && pText[i + 2] == pText[i + 3])
        {
            Reverse_1410CF770(pText, nStart, i);
            pText[i + 1] = pText[i];
            i += 3;
            if (nStart)
                pText[nStart - 1] = pText[nStart];
            nStart = i;
        }
        else
            ++i;
    }
}
