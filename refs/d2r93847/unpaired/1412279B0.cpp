// Bounded byte-string compare: stops at the length, the first difference or the first string's terminator;
// returns the difference of the bytes there. Written from the disassembly.

// 0x00000001412279B0
int sub_00000001412279B0(const unsigned char* pFirst, const unsigned char* pSecond, unsigned long long nLength)
{
    unsigned long long i = 0;
    while (nLength)
    {
        const int nFirst = pFirst[i];
        const int nSecond = pSecond[i];
        ++i;
        --nLength;
        if (!nFirst || nFirst != nSecond)
            return nFirst - nSecond;
    }
    return 0;
}
