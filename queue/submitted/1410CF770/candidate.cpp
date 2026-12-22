// Reverses each run of 16-bit characters in place; a doubled pair of doubled characters (s[i] == s[i+1] and
// s[i+2] == s[i+3]) ends a run, and the character before each finished run (after the first) takes the run's new
// first character.

// Non-original: the argument passed through an inline function, which settles the registers.
template<class T> __forceinline T ArgValue_E(T v) { return v; }
__forceinline void Reverse_1410CF770(unsigned short* pText, unsigned int nFirst, unsigned int nLast)
{
    unsigned int nIndex = nFirst;
    unsigned int& j = nIndex;   // non-original: through a reference, which settles the registers
    for (; j <= (nFirst + nLast) >> 1; ++j)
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
    // non-original: second names for the parameters, which settle the registers
    unsigned short*& pChars = pText;
    struct Count_1410CF770 { unsigned int v; };
    Count_1410CF770 tCount;
    tCount.v = nCount;
    unsigned int i = 0;
    unsigned int nStart = 0;
    while (i < nCount)
    {
        if (i == nCount - 1)
        {
            Reverse_1410CF770(pText, nStart, i);
            // non-original, no code: an empty loop; that the function has one more loop changes how the optimizer goes round
            for (int nNone = 0; nNone < 0; ++nNone) {}
            if (nStart)
                pChars[nStart - 1] = pText[nStart];
            ++i;
        }
        else if (pText[i] == pText[i + 1] && pText[i + 2] == pText[i + 3])
        {
            Reverse_1410CF770(ArgValue_E(pChars), nStart, i);
            pText[i + 1] = pText[i];
            i += 3;
            if (nStart)
                pChars[nStart - 1] = pText[nStart];
            nStart = i;
        }
        else
            ++i;
    }
}
