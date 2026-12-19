extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

// 0x00000001407C3860
void sub_00000001407C3860(char* pDest, const char* pPath)
{
    const char* pSeparator = 0;
    for (const char* p = pPath; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            pSeparator = p;
    }
    if (!pSeparator)
    {
        *pDest = 0;
        return;
    }
    const char* pEnd = pPath;
    while (pEnd < pSeparator && *pEnd)
        ++pEnd;
    unsigned long long nLength = pEnd - pPath;
    unsigned long long nCopy = nLength < 0x30B ? nLength : 0x30B;
    memcpy(pDest, pPath, nCopy);
    pDest[nCopy] = 0;
}
