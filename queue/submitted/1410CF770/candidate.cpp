// Reverses each run of 16-bit characters in place; a doubled pair of doubled characters (s[i] == s[i+1] and
// s[i+2] == s[i+3]) ends a run, and the character before each finished run (after the first) takes the run's new
// first character.

static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
inline void Reverse_1410CF770(unsigned short* pText, unsigned int nFirst, unsigned int nLast)
{
    { unsigned int j = nFirst; while ( j <= (nFirst + nLast) >> 1)
    {
        unsigned short* pFar = &pText[nFirst - j + nLast];
        unsigned short* pNear = &pText[j];
            // non-original: a loop that vanishes; it only changes how the optimizer orders what is around it
            if (VanishingLoop(0)) *reinterpret_cast<volatile char*>(3) = 0;
        // non-original: the value held in a class of one member, which settles the registers
        struct Near_1410CF770 { unsigned short v; }; Near_1410CF770 tNear; tNear.v = *pNear; unsigned short nNear = tNear.v;
        unsigned short c = *pNear;
        *pNear = *pFar;
        *pFar = c;
         ++j;
            // non-original: a loop that vanishes; it only changes how the optimizer orders what is around it
            if (VanishingLoop(0)) *reinterpret_cast<volatile char*>(3) = 0;
    } }
}

// 0x00000001410CF770
void sub_00000001410CF770(unsigned short* pText, unsigned int nCount)
{ unsigned int& l_nCount = nCount;
    unsigned int i = 0;
    unsigned int nZero = 0; unsigned int nFirstChar = nZero;
    unsigned int& nStart = nFirstChar;
    { ; if ( l_nCount > i) do
    {
        if (i == nCount - 1)
        {
            Reverse_1410CF770(pText, nStart, i);
            // non-original: a loop that vanishes; it only changes how the optimizer orders what is around it
            if (VanishingLoop(2) != 1) *reinterpret_cast<volatile char*>(3) = 0;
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
    } while ( i < l_nCount); }
}
