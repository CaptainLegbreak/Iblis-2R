struct Stream_140E33650
{
    char* pBase;                            // 0x00
    char* pRead;                            // 0x08
    char* pLimit;                           // 0x10
    char* pEnd;                             // 0x18
    char _unk0x20[0x48 - 0x20];
    int nState;                             // 0x48, negative is an error
    int nVersionA;                          // 0x4C
    int nVersionB;                          // 0x50
};

// Moves the read limit up to the next 64 KB boundary past the read position (but not past the end) and returns the
// state, with 3 reported as 2. Returns 0 when nothing is left and -1 on a version mismatch.
// 0x0000000140E33650
int sub_0000000140E33650(Stream_140E33650* pStream)
{
    int nState = pStream->nState;
    if (nState < 0)
        return nState;
    if (pStream->nVersionA != 0x10000 || pStream->nVersionB != 0x10000)
        return -1;
    char* pEnd = pStream->pEnd;
    if (pStream->pLimit == pEnd)
        return 0;
    char* pRead = pStream->pRead;
    if (pRead == pEnd)
        return 0;
    char* pBase = pStream->pBase;
    unsigned long long nNext = ((unsigned long long)(pRead - pBase) | 0xFFFF) + 1;
    unsigned long long nSize = (unsigned long long)(pEnd - pBase);
    pStream->pLimit = pBase + (nNext < nSize ? nNext : nSize);
    if (nState == 3)
        nState = 2;
    return nState;
}
